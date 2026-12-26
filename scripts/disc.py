"""The game's disc image read as the PS2's CD/DVD library would: files found by
their path in the ISO 9660 tree, sectors read by number (2,048 bytes each).

For the replays: the game streams its world sections from the disc through
the IOP (stream_read_range_start), which the interpreter has none of, so
replay_trace serves those reads from here. RLH_ISO: the image (default:
RLH_DATA with .iso after it, as the owner's copy is kept).
"""
import os
import struct

SECTOR = 2048


def iso_path():
    path = os.environ.get("RLH_ISO")
    if not path and "RLH_DATA" in os.environ:
        path = os.environ["RLH_DATA"].rstrip("/") + ".iso"
    return path if path and os.path.exists(path) else None


class Disc:
    def __init__(self, path):
        self.path = path
        self.f = open(path, "rb")
        pvd = self.sectors(16, 1)
        if pvd[1:6] != b"CD001":
            raise ValueError(f"{path}: no ISO 9660 volume descriptor")
        self.root = self.record(pvd, 156)
        self.dirs = {}

    def close(self):
        self.f.close()

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.close()

    def sectors(self, first, count):
        # pread, not seek and read: swap_check's two machines share this reader from two threads
        data = os.pread(self.f.fileno(), count * SECTOR, first * SECTOR)
        return data + bytes(count * SECTOR - len(data))

    @staticmethod
    def record(buf, at):
        """A directory record: (name, first sector, size, recording date, is a directory)."""
        n = buf[at]
        lsn, size = struct.unpack_from("<I", buf, at + 2)[0], struct.unpack_from("<I", buf, at + 10)[0]
        date, flags = bytes(buf[at + 18:at + 25]), buf[at + 25]
        name = bytes(buf[at + 33:at + 33 + buf[at + 32]]).decode("latin-1")
        return {"name": name, "lsn": lsn, "size": size, "date": date, "dir": bool(flags & 2), "len": n}

    def listing(self, d):
        key = d["lsn"]
        if key not in self.dirs:
            buf, out, at = self.sectors(d["lsn"], (d["size"] + SECTOR - 1) // SECTOR), {}, 0
            while at < d["size"]:
                if buf[at] == 0:                  # records don't cross a sector: on to the next
                    at = (at // SECTOR + 1) * SECTOR
                    continue
                r = self.record(buf, at)
                if r["name"] not in ("\0", "\1"):
                    out[r["name"].upper()] = r
                at += r["len"]
            self.dirs[key] = out
        return self.dirs[key]

    def find(self, name):
        """The record of a file named as the game names it (`\\LVL\\X.LVL;1`),
        or None."""
        d = self.root
        parts = [p for p in name.replace("/", "\\").split("\\") if p]
        for k, part in enumerate(parts):
            entries = self.listing(d)
            last = k == len(parts) - 1
            r = entries.get(part.upper()) or (entries.get(part.upper() + ";1") if last else None)
            if r is None or (not last and not r["dir"]):
                return None
            d = r
        return d
