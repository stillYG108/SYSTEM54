Breakpoint 1 at 0x11e1: file src/B8.c, line 13.
Starting program: /home/yugm/Desktop/SYSTEM54/Block A: C core and memory/LAB N8: Debug Toolchain/B8_debug 

This GDB supports auto-downloading debuginfo from the following URLs:
  <https://debuginfod.ubuntu.com>
Debuginfod has been enabled.
To make this setting permanent, add 'set debuginfod enabled on' to .gdbinit.
Downloading separate debug info for system-supplied DSO at 0x7ffff7fc3000
[###                                                                                                    ][ ###                                                                                                   ][  ###                                                                                                  ][   ###                                                                                                 ]                                                                                                           [Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, level2 (ptr=0x7fffffffd880, arr=0x7fffffffd890, count=2) at src/B8.c:13
13	    int local_l2 = arr[count - 1];
#0  level2 (ptr=0x7fffffffd880, arr=0x7fffffffd890, count=2) at src/B8.c:13
#1  0x0000555555555299 in level1 (ptr=0x7fffffffd880, arr=0x7fffffffd890, count=2) at src/B8.c:28
#2  0x000055555555531e in main () at src/B8.c:38
#1  0x0000555555555299 in level1 (ptr=0x7fffffffd880, arr=0x7fffffffd890, count=2) at src/B8.c:28
28	    level2(ptr, arr, count);
local_l1 = 52
$1 = {10, 20, 30, 40}
0x7fffffffd890:	0x0a	0x00	0x00	0x00	0x14	0x00	0x00	0x00
0x7fffffffd898:	0x1e	0x00	0x00	0x00	0x28	0x00	0x00	0x00
Hardware watchpoint 2: ptr
14	    count++;
Run till exit from #0  level2 (ptr=0x7fffffffd880, arr=0x7fffffffd890, count=2) at src/B8.c:14

Program received signal SIGSEGV, Segmentation fault.
0x00005555555551af in level3 (ptr=0x0, arr=0x7fffffffd890, count=3) at src/B8.c:9
9	    printf("[level3] Dereferencing ptr: %d\n", *ptr); 
No symbol "target_val" in current context.
Continuing.

Program terminated with signal SIGSEGV, Segmentation fault.
The program no longer exists.
