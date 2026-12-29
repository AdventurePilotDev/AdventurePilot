# Set up Jetlink on a Linux PC

Set up offroad. Keep the comma and PC online, and the PC powered and awake.

## What you need

- A GPU:
  - NVIDIA: a GeForce RTX 20 series or newer, with driver 580 or newer.
  - AMD or Intel (new, see [below](#amd-and-intel-gpus)): an AMD Radeon or an
    Intel Arc that Mesa's Vulkan driver supports.
- Ubuntu 22.04 or 24.04. Other supported distributions are listed below.
- A comma 3X or comma 4, powered separately.
- A USB 3 A-to-C data cable and a USB-A port on the PC.

## 1. Install Jetlink

Open a terminal on the PC and run:

```bash
curl -fsSL https://raw.githubusercontent.com/zoompilot/jetlink/main/install.sh | bash
```

Allow 10–30 minutes. Choose whether Jetlink should start with the PC.
On Ubuntu and Arch, the installer can install the NVIDIA driver. If prompted,
restart and run the installer again. On other distributions, follow the driver
instructions it prints, then rerun it. With an AMD or Intel GPU it installs
the Vulkan driver and Google's LiteRT instead, which takes a few minutes.

To use the web page from your phone, choose a port and password when prompted.
Port **5600** is the default; **0** disables it.

## 2. Connect the comma

The comma runs an openpilot fork with Jetlink support (zoompilot, StarPilot).
The comma's steps and its home-button icon below are zoompilot's; on another
fork, follow its own docs.

1. **Install zoompilot.** After resetting the comma, enter
   **`zoompilot/main`** as the install URL. Already on zoompilot? Select
   **main** in **Settings > Software > Target Branch**.
   Wait for installation and the reboot to finish.
2. Set **Settings > Models > Jetlink** to **USB**.
   Leave **Big Model** at its default.
3. Connect the PC's **USB-A** port to the comma's **USB-C** port.

Stay offroad and online until the comma's home-button icon turns **green**.
It pulses while the model downloads and prepares.

Run `jetlink status` to check the connection. Keep the PC awake while driving.
Read [daily use](using-jetlink.md) before driving.

## Troubleshooting

| Problem | First step |
| --- | --- |
| Installer stopped | Follow its error message, then run it again. |
| GPU or driver rejected | NVIDIA: check for an RTX 20 series or newer GPU and driver 580 or newer. AMD or Intel: see [below](#amd-and-intel-gpus). |
| Server stopped | Run `jetlink logs` and check the error. |
| Comma does not connect | Run `jetlink status`, then check the cable and the comma's **Jetlink** setting. |

[More troubleshooting](troubleshooting.md) · [Updates](releasing.md) ·
[Web page](using-jetlink.md#web-page)

<a id="amd-and-intel-gpus"></a>

## AMD and Intel GPUs

New, and tested on one GPU so far. Time a model before you drive on it.

On an AMD or Intel GPU, Jetlink runs the model with Google's LiteRT, which
uses the GPU through Vulkan. The installer:

- installs the Vulkan driver from your distribution (Mesa's, `libvulkan1` and
  `mesa-vulkan-drivers` on Ubuntu);
- downloads LiteRT 2.2.0 (21 MB) into `/opt/jetlink/litert/2.2.0`;
- checks that the server can see the GPU before it starts it.

A new GPU needs a new enough kernel and Mesa:

- **No kernel driver for the GPU.** The installer offers Ubuntu's newer
  kernel (`linux-generic-hwe-24.04` on 24.04). Restart, then run it again.
  Intel's Arc B series needs kernel 6.12 or newer.
- **"Vulkan lists only llvmpipe".** Mesa does not know the GPU yet. On
  Ubuntu 24.04 a newer Mesa comes from `ppa:kisak/kisak-mesa`. Check with
  `vulkaninfo --summary` (in `vulkan-tools`); the GPU should be listed.

With an integrated GPU and a card in the same PC, the server uses the card.
To choose another GPU, set `MESA_VK_DEVICE_SELECT=vendor:device!` in a drop-in
(`sudo systemctl edit jetlink-server`, then
`Environment=MESA_VK_DEVICE_SELECT=8086:e20b!` under `[Service]`).

Measured so far: an Intel Arc B580 on Ubuntu 24.04 (Mesa 26.3.2) ran the
Impala model in 39 ms a frame (99% of frames within 44 ms, none over 50 ms).
Larger models may not fit in the 50 ms a frame has. Run
`sudo /opt/jetlink/current/bin/jetlink-server bench --backend litert --litert-libs /opt/jetlink/litert/2.2.0`
with the service stopped to time yours, and please report the result.

<details>
<summary>Other Linux distributions</summary>

The installer also supports Debian 12, Fedora, Arch, and openSUSE Tumbleweed.
These have not been tested on hardware. Derivatives follow their base distribution.

You need systemd and glibc 2.35 or newer; Debian 11 and RHEL 9 are too old.
The installer uses apt, dnf, pacman, or zypper. With another package manager,
install `curl`, `git`, `unzip`, and libcurl first.

For WSL2 or a source install, see [advanced setup](platforms.md).

</details>
