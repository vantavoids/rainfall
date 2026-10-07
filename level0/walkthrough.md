# level0

| | |
| --- | --- |
| login | `level0` / `level0` |
| next pass (level1) | `1fe8a524fa4bec01ca4ea2a869af2a02260d4a7d5fe7e7c24d8617e6dca12d3a` |

One non-dotfile in home, a setuid binary owned by level1:

```bash
level0@RainFall:~$ ls -l
-rwsr-x---+ 1 level1 users 747441 Mar  6  2016 level0
```

setuid level1, so whatever it does, it does as level1. That's the goal: get it to do something
useful for us.

Run it bare and it segfaults. Give it an argument and it just says `No !`:

```bash
level0@RainFall:~$ ./level0
Segmentation fault (core dumped)
level0@RainFall:~$ ./level0 foo
No !
```

Crashing with no argument means it grabs `argv[1]` without checking it's there, so it wants a
parameter. And `No !` means it's comparing that parameter against one specific value. A setuid
binary guarding a magic word, so all I have to do is read the word out.

`main`, cleaned up (see `source`):

```c
if (atoi(argv[1]) == 423) {
    setresgid(egid, egid, egid);
    setresuid(euid, euid, euid);
    execve("/bin/sh", {"/bin/sh", NULL}, NULL);
} else
    fwrite("No !\n", 1, 5, stderr);
```

`atoi(argv[1])` with no NULL check is the bare-run segfault (`atoi(NULL)`). `== 423` is the
magic word, and it does `setresuid` before the shell so sh keeps level1's privileges instead of
dropping them.

Where's 423 from? `level0` is statically linked (one 747 KB blob, so no dynamic symbol table for
`ltrace` to hook), so read `main` in a disassembler. The gate is two instructions:

```
8048ed4:  call 8049710 <atoi>     ; atoi(argv[1])
8048ed9:  cmp  eax,0x1a7          ; == 423
```

`0x1a7` is 423. That `cmp` is the whole secret.

No overflow, no shellcode, just say 423:

```bash
level0@RainFall:~$ ./level0 423
$ id
uid=2030(level1) gid=2020(level0) groups=2030(level1),100(users),2020(level0)
$ cat /home/user/level1/.pass
```

euid is level1, so the read goes through.
