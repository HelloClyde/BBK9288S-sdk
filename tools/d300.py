# Derived from HelloClyde/BBK9288S-600-BBasic @ 85390b4e0e1336f876f292a3045b21d08440b732. Apache-2.0.
from pathlib import Path
import struct, hashlib
class BuildError(RuntimeError): pass
DEFAULT_TYPE="娱乐"
TYPE_OFFSET=0x0c
TYPE_SIZE=8
MAGIC_OFFSET=0x50
APMK_ICON_OFFSET=0x100
APMK_ICON_SIZE=528
APMK_ICON_HEADER_SIZE=16
APMK_ICON_FRAME_SIZE=256
APMK_ICON_FRAME_COUNT=2
APMK_ICON_HEADER=bytes.fromhex("10 00 10 00 00 02 00 00 20 00 40 00 00 02 00 00")
def encode_type_field(app_type: str) -> bytes:
    try:
        encoded = app_type.encode("gbk", errors="strict")
    except UnicodeEncodeError as error:
        raise BuildError(f"D300 application type is not GBK-encodable: {app_type!r}") from error
    if not encoded or b"\0" in encoded or len(encoded) >= TYPE_SIZE:
        raise BuildError(
            f"D300 application type must occupy 1..{TYPE_SIZE - 1} GBK bytes: "
            f"{app_type!r}"
        )
    return encoded.ljust(TYPE_SIZE, b"\0")

def validate_apmk_icon_bytes(icon: bytes, label: str) -> None:
    """Validate the native 32x32, two-plane, 4-gray Apmk LICON stream."""
    if len(icon) != APMK_ICON_SIZE:
        raise BuildError(
            f"9288S/TSW600 Apmk LICON must be exactly {APMK_ICON_SIZE} bytes; "
            f"{label} is {len(icon)} bytes"
        )
    if icon[:APMK_ICON_HEADER_SIZE] != APMK_ICON_HEADER:
        actual = icon[:APMK_ICON_HEADER_SIZE].hex(" ")
        expected = APMK_ICON_HEADER.hex(" ")
        raise BuildError(
            f"9288S/TSW600 Apmk LICON has an invalid 16-byte descriptor in "
            f"{label}: {actual}; expected {expected}"
        )
    payload_size = len(icon) - APMK_ICON_HEADER_SIZE
    expected_payload = APMK_ICON_FRAME_SIZE * APMK_ICON_FRAME_COUNT
    if payload_size != expected_payload:
        raise BuildError(
            f"Apmk LICON payload is {payload_size} bytes, expected two "
            f"{APMK_ICON_FRAME_SIZE}-byte 4-gray frames"
        )

def validate_apmk_icon(icon_path: Path) -> bytes:
    icon = icon_path.read_bytes()
    validate_apmk_icon_bytes(icon, str(icon_path))
    return icon

def validate_apmk_package(
    package: Path,
    raw: bytes,
    magic: int,
    app_type: str = DEFAULT_TYPE,
    expected_icon: bytes | None = None,
) -> None:
    data = package.read_bytes()
    if len(data) < 0x100:
        raise BuildError(f"Apmk output is truncated ({len(data)} bytes): {package}")
    if data[:4] != b"D300":
        raise BuildError(f"Apmk output has bad magic {data[:4]!r}; expected b'D300'")
    header_size = struct.unpack_from("<I", data, 4)[0]
    stored_size = struct.unpack_from("<I", data, 8)[0]
    stored_type = data[TYPE_OFFSET : TYPE_OFFSET + TYPE_SIZE]
    stored_magic = struct.unpack_from("<I", data, MAGIC_OFFSET)[0]
    if header_size != 0x80:
        raise BuildError(f"unexpected Apmk primary header size {header_size:#x}")
    if stored_size != len(data):
        raise BuildError(
            f"Apmk stored file size {stored_size} does not match actual size {len(data)}"
        )
    expected_type = encode_type_field(app_type)
    if stored_type != expected_type:
        raise BuildError(
            f"Apmk metadata type is {stored_type!r}, expected {expected_type!r} "
            f"({app_type})"
        )
    if stored_magic != magic:
        raise BuildError(
            f"Apmk metadata magic is {stored_magic:#010x}, expected {magic:#010x}"
        )
    if data[0x80:0x84] != b"EXE\0":
        raise BuildError("Apmk secondary header magic EXE\\0 is missing at offset 0x80")
    secondary_size = struct.unpack_from("<I", data, 0x84)[0]
    large_icon_offset = struct.unpack_from("<I", data, 0x88)[0]
    large_icon_size = struct.unpack_from("<I", data, 0x8C)[0]
    small_icon_offset = struct.unpack_from("<I", data, 0x90)[0]
    small_icon_size = struct.unpack_from("<I", data, 0x94)[0]
    program_offset = struct.unpack_from("<I", data, 0x98)[0]
    program_size = struct.unpack_from("<I", data, 0x9C)[0]
    if secondary_size != 0x80:
        raise BuildError(f"unexpected Apmk secondary header size {secondary_size:#x}")
    if large_icon_offset != APMK_ICON_OFFSET or large_icon_size != APMK_ICON_SIZE:
        raise BuildError(
            f"unexpected Apmk LICON range {large_icon_offset:#x}+"
            f"{large_icon_size:#x}; expected {APMK_ICON_OFFSET:#x}+"
            f"{APMK_ICON_SIZE:#x}"
        )
    if small_icon_offset != 0 or small_icon_size != 0:
        raise BuildError(
            f"unexpected Apmk SICON range {small_icon_offset:#x}+"
            f"{small_icon_size:#x}; this package uses only the two-plane LICON"
        )
    large_icon_end = large_icon_offset + large_icon_size
    if large_icon_end > len(data):
        raise BuildError("packaged Apmk LICON extends past the end of the file")
    packaged_icon = data[large_icon_offset:large_icon_end]
    validate_apmk_icon_bytes(packaged_icon, f"{package} embedded LICON")
    if expected_icon is not None and packaged_icon != expected_icon:
        raise BuildError("Apmk output does not contain an exact copy of the LICON")
    if program_offset != large_icon_end:
        raise BuildError(
            f"packaged program begins at {program_offset:#x}, immediately after "
            f"the LICON it should begin at {large_icon_end:#x}"
        )
    if program_size != len(raw):
        raise BuildError(
            f"packaged program size is {program_size}, expected raw size {len(raw)}"
        )
    program_end = program_offset + program_size
    if program_offset < 0x100 or program_end > len(data):
        raise BuildError(
            f"packaged program range {program_offset:#x}..{program_end:#x} is invalid"
        )
    if data[program_offset:program_end] != raw:
        raise BuildError(
            "Apmk output does not contain an exact copy of the linked raw image"
        )
    if program_end != len(data):
        raise BuildError(
            f"unexpected trailing bytes after program ({len(data) - program_end} bytes)"
        )
    digest = hashlib.sha256(data).hexdigest()
    print(
        f"[D300 OK] {package} ({len(data)} bytes, type={app_type}, "
        f"magic={stored_magic:#010x}, "
        f"program={program_offset:#x}+{program_size:#x}, sha256={digest})"
    )
