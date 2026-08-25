# Basic Linux Character Device Driver

A beginner-friendly Linux character device driver demonstrating:

- Module initialization and cleanup
- Dynamic major/minor number allocation
- `struct cdev`
- `struct file_operations`
- `open()`
- `read()`
- `write()`
- `release()`
- `copy_to_user()`
- `copy_from_user()`
- Device class creation
- `/dev/mychardev`

## Recommended environment

Use an Ubuntu VM created with Multipass rather than the WSL2 kernel used on the host.

## Install build tools inside the VM

```bash
sudo apt update
sudo apt install build-essential linux-headers-$(uname -r)
```

Verify:

```bash
uname -r
ls -l /lib/modules/$(uname -r)/build
```

The `build` path should exist.

## Build

```bash
make
```

This should create:

```text
mychardev.ko
```

## Load

```bash
sudo insmod mychardev.ko
```

Check:

```bash
lsmod | grep mychardev
ls -l /dev/mychardev
sudo dmesg | tail -20
```

## Test from the shell

```bash
echo "Hello Driver" | sudo tee /dev/mychardev
sudo cat /dev/mychardev
```

## Build the userspace test

```bash
gcc test_mychardev.c -o test_mychardev
sudo ./test_mychardev
```

Expected output:

```text
Driver returned: Hello from userspace!
```

## Unload

```bash
sudo rmmod mychardev
sudo dmesg | tail -20
```

## Clean

```bash
make clean
```

## Important

A kernel module executes in kernel space. Test it in the disposable VM and keep the VM isolated from important data.

The Makefile assumes a normal distribution kernel with matching headers installed. For external modules, Linux kbuild uses the running kernel's `/lib/modules/$(uname -r)/build` tree.
