# VIEWE ESP32 LVGL 2.8 PlatformIO Template

This is a template to starting an ESP32 project based on VIEWE 2.8 TFT Display.

It's is an extension to [lv-viewe-2.8](https://github.com/fbiego/lv-viewe-2.8) by [Felix Biego](https://github.com/fbiego).

Copy the [lv_conf.h](resources/lv_config.h) to [.pio/](.pio/libdeps/lolin_s3).

```bash
cp resources/lv_conf.h .pio/libdeps/lolin_s3/
```

This gives the structure of the program, feel free to edit and update the files to suite your project.

```text
project_root_dir
    - .pio
        - libdeps
            - lolin_s3
                - lv_conf.h
    include
        - ui
            - ui-related header files
        - other header files
    src
        - ui
            - ui-related source files
        - other source files
```
