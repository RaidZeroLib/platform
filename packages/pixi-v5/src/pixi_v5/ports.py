"""Finding V5 brains and controllers among the serial ports.

A brain shows up as two serial ports: "system" (USB interface 0) for uploads and "user" (interface 2) for the
program's output. A controller shows up as one port that relays both to its paired brain over the radio.
"""

import sys
from collections import defaultdict
from collections.abc import AsyncGenerator
from contextlib import asynccontextmanager
from dataclasses import dataclass
from enum import IntEnum
from os.path import normcase

import serial_asyncio
from serial.tools import list_ports
from serial.tools.list_ports_common import ListPortInfo

from pixi_v5.transport import Transport
from pixi_v5.v5 import Connection

VEX_VENDOR_ID = 0x2888
BRAIN_PRODUCT_ID = 0x0501
CONTROLLER_PRODUCT_ID = 0x0503
WIRELESS_TIMEOUT = 2.0


class PortType(IntEnum):
    SYSTEM = 0
    USER = 2


@dataclass(frozen=True)
class Device:
    system: str
    user: str | None  # None for a controller: output comes through the system port

    @property
    def wireless(self) -> bool:
        return self.user is None

    @asynccontextmanager
    async def connect(self) -> AsyncGenerator[Connection, None]:
        """Keep the system port open for the lifetime of this connection."""
        reader, writer = await serial_asyncio.open_serial_connection(url=self.system, baudrate=115200)
        try:
            transport = Transport(reader, writer)
            connection = Connection(transport)
            if self.wireless:
                with transport.timing(timeout=WIRELESS_TIMEOUT):
                    await connection.initialize_radio()
                    yield connection
            else:
                yield connection
        finally:
            if not writer.is_closing():
                writer.transport.abort()
            await writer.wait_closed()


def _identifier(usb: ListPortInfo) -> str | None:
    """Identify the physical Brain shared by both interfaces."""
    if sys.platform == "darwin":
        return usb.device[:-1]
    # Windows can omit the USB location for just one of the two ports.
    if sys.platform == "win32" and usb.serial_number:
        return usb.serial_number
    return (usb.location or "").partition(":")[0] or usb.serial_number


def _interface_number(usb: ListPortInfo) -> int | None:
    if sys.platform == "darwin":
        # macOS reports the data interface (1 or 3), one above the control interface.
        suffix = usb.device[-1]
        return int(suffix) - 1 if suffix.isdigit() else None

    suffix = (usb.location or "").partition(":")[2]
    _, separator, interface = suffix.partition(".")
    return int(interface) if separator and interface.isdigit() else None


def _port_type(usb: ListPortInfo) -> PortType | None:
    interface = _interface_number(usb)
    if interface is not None:
        return PortType(interface)

    description = usb.description or ""
    if "User" in description:
        return PortType.USER
    if "Communications" in description or "System" in description:
        return PortType.SYSTEM
    return None


def _pair_ports(first: ListPortInfo, second: ListPortInfo) -> Device | None:
    """Infer a missing Windows role only from a sibling with the same serial number."""
    a, b = _port_type(first), _port_type(second)
    if a == b:
        return None
    if a is None or b is None:
        if sys.platform != "win32" or not first.serial_number or first.serial_number != second.serial_number:
            return None

    if a == PortType.SYSTEM or b == PortType.USER:
        return Device(first.device, second.device)
    return Device(second.device, first.device)


def _matches(port: str, *names: str | None) -> bool:
    return any(name and normcase(port) == normcase(name) for name in names)


def find_devices(port: str | None = None) -> list[Device]:
    devices = []
    brains: dict[str | None, list[ListPortInfo]] = defaultdict(list)
    for usb in list_ports.comports():
        if usb.vid != VEX_VENDOR_ID:
            continue
        if usb.pid == CONTROLLER_PRODUCT_ID:
            devices.append(Device(usb.device, None))
        elif usb.pid == BRAIN_PRODUCT_ID:
            if _interface_number(usb) in (None, PortType.SYSTEM, PortType.USER):
                brains[_identifier(usb)].append(usb)

    for identifier, pair in brains.items():
        device = _pair_ports(*pair) if identifier and len(pair) == 2 else None
        if device:
            devices.append(device)
        elif not port or _matches(port, *(usb.device for usb in pair)):
            raise ValueError(
                f"incomplete or ambiguous V5 brain at {identifier or 'unknown USB location'}. "
                "Reconnect it or select another device with --device"
            )

    return devices


def find_device(port: str | None) -> Device:
    devices = find_devices(port)
    if port:
        for device in devices:
            if _matches(port, device.system, device.user):
                return device
        raise ValueError(f"{port} is not a V5 brain or controller")
    if not devices:
        raise ValueError("no V5 brain or controller found. Connect one over USB")
    if len(devices) > 1:
        names = ", ".join(device.system for device in devices)
        raise ValueError(f"several V5 devices found ({names}); choose one with --device")
    return devices[0]
