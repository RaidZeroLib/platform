"""Generates the mock build of v5-sdk from the V5 headers.

    python generate_mock.py <folder to write to>

The mock has the headers in v5/, with each function only declared, and everything in mock/. Of that, v5/mock/functions.h
and functions.cpp pass each function on to the SdkFunction that a test controls, and have their $blanks filled in here.
"""

import re
import shutil
import sys
from pathlib import Path
from string import Template
from typing import NamedTuple

HERE = Path(__file__).parent

# Up to the end of its body, the first line that is only a brace
FUNCTION = re.compile(r"^V5_SDK_FUNCTION ((.+?)(vex\w+)\((.*)\)) \{\n[\s\S]*?^\}$", re.MULTILINE)

# A parameter's name is at its end, or in the (*name) of a callback
NAME = re.compile(r"(?<=\(\*)\w+(?=\))|\w+$")


class Parameter(NamedTuple):
    """A parameter as the header writes it, such as double *data."""

    declaration: str

    @property
    def name(self) -> str:
        match = NAME.search(self.declaration)
        return match[0] if match else ""

    @property
    def c_type(self) -> str:
        if not self.name:
            return self.declaration
        before, _, after = self.declaration.rpartition(self.name)
        return before.rstrip() + after


def parse_parameters(text: str) -> list[Parameter]:
    if text == "void":
        return []
    return [Parameter(declaration) for declaration in re.split(r", (?![^()]*\))", text)]


class Function(NamedTuple):
    """A function as the header writes it, and the C++ that mocks it."""

    prototype: str
    return_type: str
    name: str
    parameters: list[Parameter]

    @property
    def is_variadic(self) -> bool:
        """Takes ..., like printf."""
        return bool(self.parameters) and self.parameters[-1].c_type == "..."

    @property
    def takes_va_list(self) -> bool:
        """Takes the va_list of a variadic caller, like vprintf."""
        return bool(self.parameters) and self.parameters[-1].c_type == "va_list"

    @property
    def formatted_parameters(self) -> list[Parameter]:
        """Only for a variadic or va_list function: its format and arguments become the finished text, since a call
        record can't hold ... or a va_list."""
        assert self.is_variadic or self.takes_va_list
        *parameters, _, _ = self.parameters
        return [*parameters, Parameter("const char *text")]

    @property
    def call_struct(self) -> str:
        parameters = self.formatted_parameters if self.is_variadic or self.takes_va_list else self.parameters
        fields = ""
        for parameter in parameters:
            if re.fullmatch(r"const char\s*\*", parameter.c_type):
                fields += f"    std::string {parameter.name};\n"
            else:
                fields += f"    {parameter.declaration};\n"
        return f"struct {self.name}_Call {{\n{fields}}};\n"

    @property
    def sdk_function_member(self) -> str:
        parameters = self.formatted_parameters if self.is_variadic or self.takes_va_list else self.parameters
        c_types = ", ".join(parameter.c_type for parameter in parameters)
        sdk_function = f"SdkFunction<{self.return_type.rstrip()}({c_types}), {self.name}_Call>"
        return f'    {sdk_function} {self.name}{{"{self.name}"}};\n'

    @property
    def c_definition(self) -> str:
        arguments = [parameter.name for parameter in self.parameters]
        body = ""
        if self.is_variadic or self.takes_va_list:
            *parameters, format_parameter, last = self.parameters
            arguments = [parameter.name for parameter in parameters] + ["text.c_str()"]
            if self.is_variadic:
                body = (
                    "    va_list args;\n"
                    f"    va_start(args, {format_parameter.name});\n"
                    f"    const std::string text = formatted({format_parameter.name}, args);\n"
                    "    va_end(args);\n"
                )
            else:
                body = f"    const std::string text = formatted({format_parameter.name}, {last.name});\n"
        forwarded_call = f"v5::mock::detail::functions(__func__).{self.name}({', '.join(arguments)})"
        return f"{self.prototype} {{\n{body}    return {forwarded_call};\n}}\n"


def main() -> None:
    if len(sys.argv) != 2:
        sys.exit("usage: generate_mock.py <folder to write to>")

    output = Path(sys.argv[1])
    functions = []
    for header in sorted((HERE / "v5").rglob("*.h")):
        header_text = header.read_text()
        matches = list(FUNCTION.finditer(header_text))
        starts = {match.start() for match in matches}
        for macro_use in re.finditer(r"^[ \t]*V5_SDK_FUNCTION", header_text, re.MULTILINE):
            if macro_use.start() not in starts:
                line = header_text.count("\n", 0, macro_use.start()) + 1
                sys.exit(
                    f"{header}:{line}: V5_SDK_FUNCTION must be followed by the return type, a vex* name and the "
                    "parameters on one line ending in {, with the body closed by a line that's only }"
                )
        for match in matches:
            prototype, return_type, name, parameters = match.groups()
            functions.append(Function(prototype, return_type, name, parse_parameters(parameters)))
        written = output / header.relative_to(HERE / "v5")
        written.parent.mkdir(parents=True, exist_ok=True)
        written.write_text(FUNCTION.sub(r"\1;", header_text))

    shutil.copytree(HERE / "mock", output, dirs_exist_ok=True, ignore=shutil.ignore_patterns("*.in"))
    blanks = {
        "call_structs": "\n".join(function.call_struct for function in functions),
        "sdk_function_members": "".join(function.sdk_function_member for function in functions),
        "c_definitions": "\n".join(function.c_definition for function in functions),
    }
    for template in (HERE / "mock").rglob("*.in"):
        written = output / template.relative_to(HERE / "mock").with_suffix("")
        written.parent.mkdir(parents=True, exist_ok=True)
        written.write_text(Template(template.read_text()).substitute(blanks))


if __name__ == "__main__":
    main()
