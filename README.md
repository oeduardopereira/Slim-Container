# Slim Container

A minimalist container engine and study case written with C. The goal with this project it is to demonstrate, in practice, how modern sandboxing tools (such as Docker, LXC and Flatpak/Bubblewrap) interact with Linux kernel to isolate proccesses, network and files.

## Technicals fundaments applyed
This project implements the "from scratch" isolation, with no external high-level libary dependencies, using Linux *syscalls*:

* **Namespaces (`clone`):**
  * `CLONE_NEWPID`: Proccesses isolation (virtual PID 1).
  * `CLONE_NEWNS`: Mounting disk isolation. 
  * `CLONE_NEWNET`: Network stack isolation.
* **Files Isolation (`chroot` & `mount`):** 
Root directory redefined using a minimal RootFS (Alpine Linux) and mount of a private `/proc` to avoid information leaking from host.
* **Control Groups (`cgroups`):** Strict limitation of hardware resources. The container its limited with 50MB of RAM (without SWAP).

## How to run

### 1. Preparing RootFS (Alpine Linux)
Container needs a base file system to run. Download and extract minirootfs from Alpine: 

```bash
mkdir rootfs
cd rootfs
wget [https://dl-cdn.alpinelinux.org/alpine/v3.19/releases/x86_64/alpine-minirootfs-3.19.1-x86_64.tar.gz](https://dl-cdn.alpinelinux.org/alpine/v3.19/releases/x86_64/alpine-minirootfs-3.19.1-x86_64.tar.gz)
tar -xzf alpine-minirootfs-3.19.1-x86_64.tar.gz
rm alpine-minirootfs-3.19.1-x86_64.tar.gz
cd ..
