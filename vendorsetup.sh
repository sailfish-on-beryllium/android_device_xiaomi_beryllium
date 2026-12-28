# Sailfish OS (hybris-17.1) build environment for beryllium.
# build/envsetup.sh sources this file.

# HADK FAQ, hybris-17.1: without this, hybris-boot.img lacks the hybris initramfs.
export TEMPORARY_DISABLE_PATH_RESTRICTIONS=true

# The QTI keymaster refuses to configure unless the boot image's os_patch_level
# equals the security patch level of the LineageOS 17.1 /system base the port
# runs on (lineage-17.1-20210213: 2021-02-05). The build default is newer.
export PLATFORM_SECURITY_PATCH=2021-02-05

# Kernel build with clang r536225 (TARGET_KERNEL_CLANG_VERSION in BoardConfig.mk):
# the integrated assembler and LLVM tools, the 32-bit vDSO cross prefix that
# arch/arm64/Makefile requires, and lld for host programs.
export LLVM=1 LLVM_IAS=1
export CROSS_COMPILE_ARM32=arm-linux-androideabi-
export HOSTLDFLAGS="-fuse-ld=lld --rtlib=compiler-rt"
