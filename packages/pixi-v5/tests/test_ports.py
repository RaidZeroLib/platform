import ntpath
from types import SimpleNamespace
from unittest.mock import AsyncMock, Mock

import pytest
from fake_v5 import FakeV5
from pixi_v5 import ports
from pixi_v5.protocol import Product, SystemFlags


def brain_port(name, serial, location, description="USB Serial Device"):
    return SimpleNamespace(
        device=name,
        serial_number=serial,
        location=location,
        description=description,
        vid=ports.VEX_VENDOR_ID,
        pid=ports.BRAIN_PRODUCT_ID,
    )


def test_multiple_brains_use_physical_usb_location(monkeypatch):
    devices = [
        brain_port("ACM0", None, "1-1:1.0"),
        brain_port("ACM1", None, "1-2:1.0"),
        brain_port("ACM2", None, "1-2:1.2"),
        brain_port("ACM3", None, "1-1:1.2"),
    ]
    monkeypatch.setattr(ports.sys, "platform", "linux")
    monkeypatch.setattr(ports.list_ports, "comports", lambda: devices)
    with pytest.raises(ValueError, match="--device"):
        ports.find_device(None)
    assert ports.find_device("ACM2") == ports.Device("ACM1", "ACM2")


def test_usb_hub_port_number_is_not_an_interface(monkeypatch):
    monkeypatch.setattr(ports.sys, "platform", "win32")
    system = brain_port("COM4", None, "1-1.3", "System")
    user = brain_port("COM5", None, "1-1.3:x.2")
    monkeypatch.setattr(ports.list_ports, "comports", lambda: [system, user])
    assert ports.find_devices() == [ports.Device("COM4", "COM5")]
    system.description = ""
    with pytest.raises(ValueError, match="incomplete"):
        ports.find_devices()


def test_ports_without_identifiers_are_not_paired(monkeypatch):
    devices = [brain_port("COM4", None, None, "System"), brain_port("COM5", None, None, "User")]
    monkeypatch.setattr(ports.sys, "platform", "win32")
    monkeypatch.setattr(ports.list_ports, "comports", lambda: devices)
    with pytest.raises(ValueError, match="incomplete"):
        ports.find_devices()


def test_incomplete_brain_does_not_silently_select_controller(monkeypatch):
    monkeypatch.setattr(ports.sys, "platform", "linux")
    devices = [
        brain_port("system", None, "1-1:1.0"),
        SimpleNamespace(device="radio", vid=ports.VEX_VENDOR_ID, pid=ports.CONTROLLER_PRODUCT_ID),
    ]
    monkeypatch.setattr(ports.list_ports, "comports", lambda: devices)
    with pytest.raises(ValueError, match="incomplete"):
        ports.find_device(None)
    assert ports.find_device("radio").wireless


async def test_connect_releases_system_port_on_error(monkeypatch):
    reader, writer = FakeV5().streams()
    writer.abort = Mock()
    writer.wait_closed = AsyncMock()
    connect = AsyncMock(return_value=(reader, writer))
    monkeypatch.setattr(ports.serial_asyncio, "open_serial_connection", connect)
    with pytest.raises(OSError, match="upload failed"):
        async with ports.Device("system", "user").connect():
            writer.transport.abort.assert_not_called()
            raise OSError("upload failed")
    writer.transport.abort.assert_called_once()
    writer.wait_closed.assert_awaited_once()


async def test_controller_timing_is_scoped_to_connection(monkeypatch):
    controller = FakeV5(product=Product.CONTROLLER)
    controller.flags |= SystemFlags.DOWNLOAD
    streams = controller.streams()
    link = ports.Transport(*streams, timeout=0.3)
    monkeypatch.setattr(ports, "Transport", lambda reader, writer: link)
    monkeypatch.setattr(ports.serial_asyncio, "open_serial_connection", AsyncMock(return_value=streams))

    async with ports.Device("radio", None).connect() as connection:
        assert link.timeout == ports.WIRELESS_TIMEOUT
        assert connection.on_download_channel
    assert link.timeout == 0.3
    assert not controller.events


def test_windows_pairs_only_siblings_with_one_known_interface(monkeypatch):
    devices = [
        brain_port("COM5", "A", "1-1.4.4:x.2"),
        brain_port("COM9", "B", None),
        brain_port("COM4", "A", None),
        brain_port("COM8", "B", "1-1.4.5:x.0"),
    ]
    monkeypatch.setattr(ports.sys, "platform", "win32")
    monkeypatch.setattr(ports.list_ports, "comports", lambda: devices)
    monkeypatch.setattr(ports, "normcase", ntpath.normcase)
    assert ports.find_device("com4") == ports.Device("COM4", "COM5")
    assert ports.find_device("com9") == ports.Device("COM8", "COM9")

    devices.pop()
    with pytest.raises(ValueError, match="incomplete"):
        ports.find_device("com9")

    devices[2].serial_number = None
    with pytest.raises(ValueError, match="incomplete"):
        ports.find_device("com5")

    devices[2].serial_number = "A"
    devices[0].location = None
    with pytest.raises(ValueError):
        ports.find_devices()


@pytest.mark.parametrize("interface", ["0", "1"])
def test_windows_rejects_incomplete_or_duplicate_interfaces(monkeypatch, interface):
    devices = [brain_port("COM4", "A", "1-1:x.0"), brain_port("COM5", "A", f"1-1:x.{interface}")]
    monkeypatch.setattr(ports.sys, "platform", "win32")
    monkeypatch.setattr(ports.list_ports, "comports", lambda: devices)
    with pytest.raises(ValueError, match="ambiguous"):
        ports.find_devices()


def test_unsupported_interfaces_are_ignored_before_pairing(monkeypatch):
    devices = [
        brain_port("COM4", "A", "1-1:x.0"),
        brain_port("COM5", "A", "1-1:x.1", "User"),
        brain_port("COM6", "A", "1-1:x.2"),
        brain_port("COM7", "B", "1-2:x.3"),
        SimpleNamespace(device="COM8", vid=ports.VEX_VENDOR_ID, pid=ports.CONTROLLER_PRODUCT_ID),
    ]
    monkeypatch.setattr(ports.sys, "platform", "win32")
    monkeypatch.setattr(ports.list_ports, "comports", lambda: devices)
    assert ports.find_device("COM4") == ports.Device("COM4", "COM6")
    assert ports.find_device("COM8").wireless
    assert len(ports.find_devices()) == 2


def test_macos_pairs_by_usb_modem_name(monkeypatch):
    devices = [
        SimpleNamespace(device="/dev/cu.usbmodem" + suffix, vid=ports.VEX_VENDOR_ID, pid=ports.BRAIN_PRODUCT_ID)
        for suffix in ("1233", "1232", "1231")
    ]
    monkeypatch.setattr(ports.sys, "platform", "darwin")
    monkeypatch.setattr(ports.list_ports, "comports", lambda: devices)
    assert ports.find_device(None) == ports.Device("/dev/cu.usbmodem1231", "/dev/cu.usbmodem1233")
