#pragma once

#include <cursor/cursor_dump_00000000.h>
#include <cursor/cursor_dump_00000001.h>
#include <cursor/cursor_dump_00000002.h>
#include <cursor/cursor_dump_00000003.h>
#include <cursor/cursor_dump_00000004.h>
#include <cursor/cursor_dump_00000005.h>

static const gdiPalette* testcase_palette[] = {
&cursor_dump_00000000_palette,
&cursor_dump_00000001_palette,
&cursor_dump_00000002_palette,
&cursor_dump_00000003_palette,
&cursor_dump_00000004_palette,
&cursor_dump_00000005_palette,
};

static const rdpPointer* testcase_pointer[] = {
&cursor_dump_00000000_pointer,
&cursor_dump_00000001_pointer,
&cursor_dump_00000002_pointer,
&cursor_dump_00000003_pointer,
&cursor_dump_00000004_pointer,
&cursor_dump_00000005_pointer,
};

static const uint8_t* testcase_image_bgra32[] = {
cursor_dump_00000000_image_bgra32,
cursor_dump_00000001_image_bgra32,
cursor_dump_00000002_image_bgra32,
cursor_dump_00000003_image_bgra32,
cursor_dump_00000004_image_bgra32,
cursor_dump_00000005_image_bgra32,
};
