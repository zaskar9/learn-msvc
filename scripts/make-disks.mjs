// Builds one 1.44 MB MS-DOS floppy disk image per lesson.
//
// Every folder in code/ becomes public/disks/<folder>.img, with the
// folder name (upper case) as the volume label. Subfolders become
// subdirectories. Text files get MS-DOS line endings (CR LF).
//
// The image is a plain FAT12 file system, as written by FORMAT A: /F:1.44
// under MS-DOS 5.0. It needs no external tools, so it runs the same on
// macOS, Linux and in GitHub Actions.

import { readdirSync, readFileSync, writeFileSync, mkdirSync, statSync } from 'node:fs';
import { join, extname } from 'node:path';

const SRC = 'code';
const OUT = join('public', 'disks');

const SECTOR = 512;
const TOTAL_SECTORS = 2880;
const SECTORS_PER_FAT = 9;
const FAT_COUNT = 2;
const ROOT_ENTRIES = 224;
const ROOT_SECTORS = (ROOT_ENTRIES * 32) / SECTOR; // 14
const FIRST_FAT = 1;
const FIRST_ROOT = FIRST_FAT + FAT_COUNT * SECTORS_PER_FAT; // 19
const FIRST_DATA = FIRST_ROOT + ROOT_SECTORS; // 33
const CLUSTERS = TOTAL_SECTORS - FIRST_DATA; // one sector per cluster

const TEXT_TYPES = new Set(['.cpp', '.c', '.h', '.def', '.rc', '.rc2', '.mak', '.txt', '.bat']);

function bootSector(label, serial) {
	const b = Buffer.alloc(SECTOR);
	b.set([0xeb, 0x3c, 0x90], 0); // jump over the parameter block
	b.write('MSDOS5.0', 3, 'ascii');
	b.writeUInt16LE(SECTOR, 11);
	b.writeUInt8(1, 13); // sectors per cluster
	b.writeUInt16LE(1, 14); // reserved sectors
	b.writeUInt8(FAT_COUNT, 16);
	b.writeUInt16LE(ROOT_ENTRIES, 17);
	b.writeUInt16LE(TOTAL_SECTORS, 19);
	b.writeUInt8(0xf0, 21); // media descriptor: 3.5" 1.44 MB
	b.writeUInt16LE(SECTORS_PER_FAT, 22);
	b.writeUInt16LE(18, 24); // sectors per track
	b.writeUInt16LE(2, 26); // heads
	b.writeUInt32LE(0, 28); // hidden sectors
	b.writeUInt32LE(0, 32); // large sector count (unused)
	b.writeUInt8(0x00, 36); // drive number
	b.writeUInt8(0x29, 38); // extended boot signature
	b.writeUInt32LE(serial, 39);
	b.write(label.padEnd(11, ' '), 43, 'ascii');
	b.write('FAT12   ', 54, 'ascii');
	// Boot code: print a message through the BIOS, then wait for a key and reboot.
	const msg = 'This is a data disk for Learn Visual C++ 1.0.\r\nRemove it and press any key.\r\n\0';
	const code = [
		0xfa, 0x31, 0xc0, 0x8e, 0xd8, 0x8e, 0xd0, 0xbc, 0x00, 0x7c, 0xfb, // cli; xor ax,ax; ds=ss=0; sp=7C00; sti
		0xbe, 0x00, 0x00, // mov si, msg (patched below)
		0xac, 0x08, 0xc0, 0x74, 0x09, 0xb4, 0x0e, 0xbb, 0x07, 0x00, 0xcd, 0x10, 0xeb, 0xf2, // print loop
		0x31, 0xc0, 0xcd, 0x16, 0xcd, 0x19, // wait for key; int 19h
	];
	const codeAt = 0x3e;
	const msgAt = codeAt + code.length;
	code[12] = (0x7c00 + msgAt) & 0xff;
	code[13] = (0x7c00 + msgAt) >> 8;
	b.set(code, codeAt);
	b.write(msg, msgAt, 'ascii');
	b.writeUInt16LE(0xaa55, 510);
	return b;
}

function setFat12(fat, cluster, value) {
	const off = Math.floor((cluster * 3) / 2);
	if (cluster % 2 === 0) {
		fat[off] = value & 0xff;
		fat[off + 1] = (fat[off + 1] & 0xf0) | ((value >> 8) & 0x0f);
	} else {
		fat[off] = (fat[off] & 0x0f) | ((value << 4) & 0xf0);
		fat[off + 1] = (value >> 4) & 0xff;
	}
}

function dosDateTime(d) {
	const time = (d.getHours() << 11) | (d.getMinutes() << 5) | Math.floor(d.getSeconds() / 2);
	const date = ((d.getFullYear() - 1980) << 9) | ((d.getMonth() + 1) << 5) | d.getDate();
	return { time, date };
}

function shortName(file) {
	const m = /^([A-Z0-9_$~!#%&\-]{1,8})(?:\.([A-Z0-9_$~!#%&\-]{1,3}))?$/.exec(file.toUpperCase());
	if (!m) throw new Error(`"${file}" is not a valid MS-DOS 8.3 file name`);
	return (m[1].padEnd(8, ' ') + (m[2] ?? '').padEnd(3, ' '));
}

// A directory tree: { name, data } for files, { name, children } for directories.
function makeDisk(name, entries, now) {
	const img = Buffer.alloc(TOTAL_SECTORS * SECTOR);
	const label = name.toUpperCase().slice(0, 11);
	const serial = ((now.getTime() / 1000) >>> 0) ^ 0x19930201;
	bootSector(label, serial).copy(img, 0);

	const fat = Buffer.alloc(SECTORS_PER_FAT * SECTOR);
	setFat12(fat, 0, 0xff0);
	setFat12(fat, 1, 0xfff);
	const { time, date } = dosDateTime(now);

	let next = 2;
	const allocate = (bytes) => {
		const clusters = Math.ceil(bytes / SECTOR);
		if (clusters === 0) return 0;
		if (next - 2 + clusters > CLUSTERS) throw new Error(`disk ${name} is full`);
		const start = next;
		for (let i = 0; i < clusters; i++) {
			const c = start + i;
			setFat12(fat, c, i === clusters - 1 ? 0xfff : c + 1);
		}
		next += clusters;
		return start;
	};
	const writeAt = (cluster, buf) => buf.copy(img, (FIRST_DATA + cluster - 2) * SECTOR);

	const dirEntry = (buf, index, name11, attr, cluster, size) => {
		const e = buf.subarray(index * 32, index * 32 + 32);
		e.write(name11, 0, 'ascii');
		e.writeUInt8(attr, 11);
		e.writeUInt16LE(time, 22);
		e.writeUInt16LE(date, 24);
		e.writeUInt16LE(cluster, 26);
		e.writeUInt32LE(size, 28);
	};

	// Write the entries of one directory into buf, starting at index first.
	const fillDir = (buf, first, list, selfCluster) => {
		let i = first;
		for (const en of list) {
			if (en.children) {
				const count = 2 + en.children.length;
				const dbuf = Buffer.alloc(Math.ceil((count * 32) / SECTOR) * SECTOR);
				const c = allocate(dbuf.length);
				dirEntry(dbuf, 0, '.          ', 0x10, c, 0);
				dirEntry(dbuf, 1, '..         ', 0x10, selfCluster, 0);
				fillDir(dbuf, 2, en.children, c);
				writeAt(c, dbuf);
				dirEntry(buf, i++, shortName(en.name), 0x10, c, 0);
			} else {
				const c = allocate(en.data.length);
				if (c) writeAt(c, en.data);
				dirEntry(buf, i++, shortName(en.name), 0x20, c, en.data.length);
			}
		}
	};

	if (entries.length + 1 > ROOT_ENTRIES) throw new Error('too many files for the root directory');
	const root = Buffer.alloc(ROOT_SECTORS * SECTOR);
	dirEntry(root, 0, label.padEnd(11, ' '), 0x08, 0, 0); // volume label
	fillDir(root, 1, entries, 0);

	for (let i = 0; i < FAT_COUNT; i++) fat.copy(img, (FIRST_FAT + i * SECTORS_PER_FAT) * SECTOR);
	root.copy(img, FIRST_ROOT * SECTOR);
	return img;
}

function readTree(dir) {
	const names = readdirSync(dir).filter((n) => !n.startsWith('.')).sort();
	const dirs = names.filter((n) => statSync(join(dir, n)).isDirectory());
	const files = names.filter((n) => statSync(join(dir, n)).isFile());
	return [
		...files.map((n) => {
			let data = readFileSync(join(dir, n));
			if (TEXT_TYPES.has(extname(n).toLowerCase())) {
				const text = data.toString('latin1').replace(/\r\n/g, '\n').replace(/\n/g, '\r\n');
				data = Buffer.from(text, 'latin1');
			}
			return { name: n, data };
		}),
		...dirs.map((n) => ({ name: n, children: readTree(join(dir, n)) })),
	];
}

mkdirSync(OUT, { recursive: true });
const now = new Date();
let count = 0;
for (const disk of readdirSync(SRC).sort()) {
	const dir = join(SRC, disk);
	if (!statSync(dir).isDirectory()) continue;
	const img = makeDisk(disk, readTree(dir), now);
	writeFileSync(join(OUT, `${disk}.img`), img);
	count++;
}
console.log(`make-disks: wrote ${count} disk image(s) to ${OUT}`);
