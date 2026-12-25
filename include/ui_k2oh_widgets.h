// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "ui_icon.h"

#include "theme_manager.h"

#include <lvgl.h>

#include <cstring>
#include <string>

/**
 * @brief Setters shared by the K2-OpenHost views.
 *
 * The views refresh on every status update (4 Hz while heating), and each LVGL
 * write relayouts and invalidates its widget. On the K2's T113 that redraw is what
 * makes the screen slow, so these skip values that did not change.
 */
namespace helix::ui::k2oh {

inline lv_obj_t* child(lv_obj_t* parent, const char* name) {
    return parent ? lv_obj_find_by_name(parent, name) : nullptr;
}

inline void set_label(lv_obj_t* label, const std::string& text) {
    if (label && std::strcmp(lv_label_get_text(label), text.c_str()) != 0) {
        lv_label_set_text(label, text.c_str());
    }
}

inline void set_text(lv_obj_t* parent, const char* name, const std::string& text) {
    set_label(child(parent, name), text);
}

inline void set_hidden(lv_obj_t* obj, bool hidden) {
    if (obj) {
        lv_obj_set_flag(obj, LV_OBJ_FLAG_HIDDEN, hidden);
    }
}

inline void set_text_color(lv_obj_t* obj, lv_color_t color) {
    if (obj && !lv_color_eq(lv_obj_get_style_text_color(obj, LV_PART_MAIN), color)) {
        lv_obj_set_style_text_color(obj, color, LV_PART_MAIN);
    }
}

/// Icon in a variant named like its theme colour ("primary", "success", "warning").
inline void set_icon_variant(lv_obj_t* icon, const char* variant) {
    if (icon && !lv_color_eq(lv_obj_get_style_text_color(icon, LV_PART_MAIN),
                             theme_manager_get_color(variant))) {
        ui_icon_set_variant(icon, variant);
    }
}

/// Setting the same file again re-reads its header and relayouts the image.
inline void set_image(lv_obj_t* img, const char* path) {
    if (!img || !path || !*path) {
        return;
    }
    const void* src = lv_image_get_src(img);
    if (!src || lv_image_src_get_type(src) != LV_IMAGE_SRC_FILE ||
        std::strcmp(static_cast<const char*>(src), path) != 0) {
        lv_image_set_src(img, path);
    }
}

} // namespace helix::ui::k2oh
