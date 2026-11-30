//! ppcdis: disassemble Xenon code (VMX128 included) from a VA-laid-out PE, using the `powerpc` crate.
//!
//! Usage: ppcdis <pe> <0xADDR> [count]
//!   Without count, disassembles the whole .pdata function containing ADDR (from <pe>'s own .pdata).
//!   Annotates branch targets with `sub_XXXXXXXX` and lis/addi pairs that point at C strings.
use powerpc::{Extensions, Ins};
use std::{env, fs};

const BASE: u32 = 0x8200_0000;

fn be32(d: &[u8], off: usize) -> u32 {
    u32::from_be_bytes([d[off], d[off + 1], d[off + 2], d[off + 3]])
}
fn le32(d: &[u8], off: usize) -> u32 {
    u32::from_le_bytes([d[off], d[off + 1], d[off + 2], d[off + 3]])
}

/// .pdata entries (start, length in bytes) from the PE header's exception directory (data dir 3).
fn pdata(d: &[u8]) -> Vec<(u32, u32)> {
    let nt = le32(d, 0x3c) as usize;
    let dir = nt + 24 + 96 + 3 * 8;
    let (rva, size) = (le32(d, dir) as usize, le32(d, dir + 4) as usize);
    let mut v: Vec<(u32, u32)> = (0..size / 8)
        .map(|i| {
            let o = rva + i * 8;
            let w = be32(d, o + 4);
            (be32(d, o), ((w >> 8) & 0x3f_ffff) * 4)
        })
        .filter(|&(s, n)| s != 0 && n != 0)
        .collect();
    v.sort();
    v
}

fn cstring(d: &[u8], va: u32) -> Option<String> {
    let off = va.checked_sub(BASE)? as usize;
    if off >= d.len() || (off > 0 && d[off - 1] != 0) {
        return None;
    }
    let end = d[off..].iter().position(|&b| b == 0)? + off;
    let s = &d[off..end];
    if s.len() >= 3 && s.len() < 200 && s.iter().all(|&b| (0x20..0x7f).contains(&b) || b == b'\n' || b == b'\t') {
        Some(String::from_utf8_lossy(s).replace('\n', "\n"))
    } else {
        None
    }
}

fn main() {
    let a: Vec<String> = env::args().collect();
    if a.len() < 3 {
        eprintln!("usage: ppcdis <pe> <0xADDR> [count]");
        std::process::exit(2);
    }
    let d = fs::read(&a[1]).expect("read pe");
    let addr = u32::from_str_radix(a[2].trim_start_matches("0x"), 16).expect("addr");
    let funcs = pdata(&d);
    let (start, end) = if let Some(n) = a.get(3) {
        (addr, addr + 4 * n.parse::<u32>().expect("count"))
    } else {
        match funcs.iter().rev().find(|&&(s, n)| s <= addr && addr < s + n) {
            Some(&(s, n)) => (s, s + n),
            None => (addr, addr + 4 * 64),
        }
    };
    println!("# sub_{start:08X} .. {end:08X} ({} insns)", (end - start) / 4);
    let mut lis = [None::<u32>; 32];
    let mut pc = start;
    while pc < end {
        let code = be32(&d, (pc - BASE) as usize);
        let ins = Ins::new(code, Extensions::xenon());
        let txt = ins.simplified().to_string();
        let mut note = String::new();
        if let Some(t) = ins.branch_dest(pc) {
            note = format!("loc_{t:08X}");
            if let Some(&(s, _)) = funcs.iter().find(|&&(s, _)| s == t) {
                note = format!("-> sub_{s:08X}");
            }
        }
        let op = code >> 26;
        let (rd, ra, imm) = ((code >> 21) & 31, (code >> 16) & 31, code & 0xffff);
        if op == 15 && ra == 0 {
            lis[rd as usize] = Some(imm << 16);
        } else if [14, 32, 34, 40, 42, 48, 50].contains(&op) && ra != 0 {
            if let Some(hi) = lis[ra as usize] {
                let va = hi.wrapping_add(imm as i16 as i32 as u32);
                note = match cstring(&d, va) {
                    Some(s) => format!("{va:08X} \"{s}\""),
                    None => format!("{va:08X}"),
                };
            }
        }
        if !ins.defs().iter().all(|x| !matches!(x, powerpc::Argument::GPR(_))) {
            for x in ins.defs().iter() {
                if let powerpc::Argument::GPR(g) = x {
                    if !(op == 15 && ra == 0) {
                        lis[g.0 as usize] = None;
                    }
                }
            }
        }
        if note.is_empty() {
            println!("{pc:08X}: {code:08x}  {txt}");
        } else {
            println!("{pc:08X}: {code:08x}  {txt:<40} ; {note}");
        }
        pc += 4;
    }
}
