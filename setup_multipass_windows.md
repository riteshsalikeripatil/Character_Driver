# Multipass Setup on Windows

Install Multipass on Windows using the official installer.

After installation, open PowerShell and check:

```powershell
multipass version
```

Create a VM:

```powershell
multipass launch 24.04 --name driver-lab --cpus 2 --memory 2G --disk 10G
```

Enter it:

```powershell
multipass shell driver-lab
```

Inside Ubuntu:

```bash
sudo apt update
sudo apt install build-essential linux-headers-$(uname -r)
```

Then verify:

```bash
uname -r
ls -l /lib/modules/$(uname -r)/build
```

Copy this project into the VM, or clone it from your Git repository.

When finished:

```powershell
multipass stop driver-lab
```

To permanently remove the VM:

```powershell
multipass delete driver-lab
multipass purge
```
