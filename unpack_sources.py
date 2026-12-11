"""Extract the public SixM source files; never overwrite or execute them."""
from pathlib import Path, PurePosixPath
from shutil import copyfileobj
from stat import S_IFMT, S_IFREG, S_IFDIR
from zipfile import ZipFile

root = Path(__file__).resolve().parent
dest = root / "sixm-source"

def main():
    with ZipFile(root / "SixM-Alpha-50b-Developer-Source.zip") as source:
        index = source.infolist()
        if len(index) > 8000 or sum(i.file_size for i in index) > 128 * 1024**2:
            raise SystemExit("Unexpected archive size.")
        files, seen = [], set()
        for item in index:
            parts = PurePosixPath(item.filename).parts
            mode = S_IFMT(item.external_attr >> 16)
            if (not parts or parts[0] not in {"client", "server", "freeworld"} or
                any(p in {".", ".."} or ":" in p or chr(92) in p or p != p.rstrip(" .")
                    or any(ord(c) < 32 for c in p) for p in parts) or
                mode not in (0, S_IFREG, S_IFDIR)):
                raise SystemExit(f"Unsafe path: {item.filename!r}")
            key = tuple(p.casefold() for p in parts)
            if key in seen:
                raise SystemExit(f"Duplicate path: {item.filename!r}")
            seen.add(key)
            files.append((item, parts))
        if dest.exists() or dest.is_symlink():
            raise SystemExit("Move your existing sixm-source folder or use a fresh clone.")
        dest.mkdir()
        for item, parts in files:
            target = dest.joinpath(*parts)
            if item.is_dir():
                target.mkdir(parents=True, exist_ok=True)
            else:
                target.parent.mkdir(parents=True, exist_ok=True)
                with source.open(item) as src, target.open("xb") as dst:
                    copyfileobj(src, dst)
    print(f"Extracted {len(files)} entries to {dest}")

if __name__ == "__main__":
    main()
