"""Reproducible .NET Framework builds.
Only timestamps and module IDs are normalized. No release EXE is an input.
"""
from pathlib import Path
import hashlib
import struct
import uuid
import zipfile
import pefile



def zip_dates(archive):
    """Use recorded dates for ZIP entries regardless of Git checkout time."""
    replacement = archive.with_suffix('.fixed')
    with zipfile.ZipFile(archive) as src, zipfile.ZipFile(replacement, 'w') as dst:
        for entry in src.infolist():
            data = src.read(entry)
            entry.date_time = (1980,1,1,0,0,0)
            entry.external_attr = 0o100644 << 16
            dst.writestr(entry, data)
    replacement.replace(archive)

def metadata_offsets(data):
    """Locate the PE timestamp and the only GUID in the CLR metadata heap."""
    with pefile.PE(data=data, fast_load=True) as image:
        stamp = image.FILE_HEADER.get_field_absolute_offset('TimeDateStamp')
        clr = image.OPTIONAL_HEADER.DATA_DIRECTORY[14].VirtualAddress
        pos = image.get_offset_from_rva(clr)
        rva, size = struct.unpack_from('<II', data, pos+8)
        start = image.get_offset_from_rva(rva)
    if data[start:start+4] != b'BSJB':
        raise ValueError('Metadati CLR non validi')
    pos = start + 16 + struct.unpack_from('<I', data, start+12)[0]
    count = struct.unpack_from('<H', data, pos+2)[0]
    pos += 4
    for _ in range(count):
        off, length = struct.unpack_from('<II', data, pos)
        pos += 8
        end = data.index(b'\0', pos, start+size)
        if data[pos:end] == b'#GUID' and length == 16 and off+length <= size:
            return stamp, start+off
        pos = (end+4) & ~3
    raise ValueError('Formato MVID del compilatore diverso da quello di riferimento')

def type_name(guid):
    return ('<PrivateImplementationDetails>{'+str(guid).upper()+'}').encode('ascii')


def finalize(exe):
    """Derive the module ID from the freshly compiled image, excluding volatile fields."""
    data=exe.read_bytes()
    stamp,pos=metadata_offsets(data)
    original=uuid.UUID(bytes_le=data[pos:pos+16])
    canonical=bytearray(data.replace(type_name(original),type_name(uuid.UUID(int=0))))
    struct.pack_into('<I',canonical,stamp,0)
    canonical[pos:pos+16]=bytes(16)
    identity=uuid.UUID(bytes=hashlib.sha256(canonical).digest()[:16],version=4)
    canonical[pos:pos+16]=identity.bytes_le
    exe.write_bytes(canonical.replace(type_name(uuid.UUID(int=0)),type_name(identity)))
