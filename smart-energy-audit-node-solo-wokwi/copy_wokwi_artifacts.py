Import("env")
import os
import shutil


def copy_artifacts(source, target, env):
    build_dir = env.subst("$BUILD_DIR")
    project_dir = env.subst("$PROJECT_DIR")
    output_dir = os.path.join(project_dir, "build")
    os.makedirs(output_dir, exist_ok=True)

    bin_src = os.path.join(build_dir, "firmware.bin")
    elf_src = os.path.join(build_dir, "firmware.elf")
    bin_dst = os.path.join(output_dir, "firmware.bin")
    elf_dst = os.path.join(output_dir, "firmware.elf")

    if os.path.exists(bin_src):
        shutil.copy2(bin_src, bin_dst)
        print(f"Copied: {bin_src} -> {bin_dst}")

    if os.path.exists(elf_src):
        shutil.copy2(elf_src, elf_dst)
        print(f"Copied: {elf_src} -> {elf_dst}")


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", copy_artifacts)
