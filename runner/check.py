from unicorn import *
from unicorn.arm_const import *
from pathlib import Path
import struct
def check(k,rom,typed):
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    u.ctl_set_cpu_model(UC_CPU_ARM_946)
    u.mem_map(0,0x100000)
    start,end={3:(0x9e28,0x9ec8),9:(0x168f8,0x16950),7:(0x16950,0x169a8)}[k]
    code=Path('3.bin' if k==3 else '9.bin').read_bytes()
    assert len(code)==end-start
    u.mem_write(start,code)
    for addr in [0xd784,0x164f8,0xb868]:u.mem_write(addr,bytes.fromhex("1eff2fe1"))
    calls=[]
    def call(u,addr,size,data):
        if addr in (0xd784,0x164f8,0xb868):
            args=[u.reg_read(x) for x in range(UC_ARM_REG_R0,UC_ARM_REG_R3+1)]
            calls.append(addr)
            if addr==0xd784:
                assert args[0]==(256 if len(calls)==1 else 128)
                u.reg_write(UC_ARM_REG_R0,0x70000 if len(calls)==1 else 0x71000)
            if addr==0x164f8:
                assert args==[0x71000,128,0x680e238,65]
                assert struct.unpack('<4I',u.mem_read(0x80000,16))==(66,67,68,5)
            if addr==0xb868:assert args[:2]==[0x680f414,0x71000]
    u.hook_add(UC_HOOK_CODE,call)
    u.reg_write(UC_ARM_REG_SP,0x80000)
    u.reg_write(UC_ARM_REG_R4,typed)
    u.reg_write(UC_ARM_REG_R5,42)
    u.reg_write(UC_ARM_REG_R10,0x50000)
    u.mem_write(0x500ac,b'ABCD'+bytes(12)+b'\x05')
    u.reg_write(UC_ARM_REG_R11 if k==3 else UC_ARM_REG_R6,0x60000)
    u.mem_write(0x60000,rom+b'\0')
    u.mem_write(0x80008,bytes([222])*260)
    u.emu_start(start,end,count=9000)
    assert u.mem_read(0x80108,4)==b'\xde'*4
    assert u.mem_read(0x60000,len(rom))==rom
    if len(rom)>249:
        assert u.reg_read(UC_ARM_REG_PC)!=end
        return
    assert u.reg_read(UC_ARM_REG_PC)==end and u.reg_read(UC_ARM_REG_SP)==0x80000
    if k==3:
        assert calls==[0xd784,0xd784,0x164f8,0xb868] and u.reg_read(UC_ARM_REG_R5)==42
        assert u.reg_read(UC_ARM_REG_R6)==0x71000
    else:
        assert not calls and u.reg_read(UC_ARM_REG_R5)==0
        assert bool(u.reg_read(UC_ARM_REG_CPSR)&(1<<30))==(not typed)
    prefix,slash,name=rom.rpartition(b'/')
    expected=prefix+slash+b'saves/'+name[:-3]+b'sav\0'
    got=u.mem_read(u.reg_read(UC_ARM_REG_R11) if k==3 else 0x80008,len(expected))
    assert got==expected,(k,got,expected)
for k in [3,7,9]:
    for rom in ['test.gba','/a.GBA','fat:/dir/子目录/a.b.c.gba','0:/ゲーム/名前.gba','a'*245+'.gba','a'*246+'.gba']:
        for typed in (0,1):check(k,rom.encode(),typed)
    print(k,'ARM path tests passed')
