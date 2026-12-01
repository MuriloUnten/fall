#include <stdio.h>
#include <string.h>
#include <math.h>

#define CLAY_IMPLEMENTATION
#include "./clay.h"
#include "./clay_renderer_raylib.h"
#include "./raylib/include/raylib.h"
#include "./tinyfiledialogs/tinyfiledialogs.h"

#define MIN(x, y) x < y ? x : y
#define MAX(x, y) x > y ? x : y
#define LIKELY(x)   __builtin_expect(!!(x), 1)
#define UNLIKELY(x) __builtin_expect(!!(x), 0)

#define INITIAL_SCREEN_WIDTH  1600
#define INITIAL_SCREEN_HEIGHT 900

const uint32_t FONT_ID_BODY_24 = 0;
const uint32_t FONT_ID_BODY_16 = 1;

#define COLOR_ORANGE               (Clay_Color) { 225, 138,  50, 255 }
#define COLOR_BLUE                 (Clay_Color) { 111, 173, 162, 255 }
#define COLOR_LIGHT                (Clay_Color) { 230, 230, 230, 255 }
#define COLOR_RED                  (Clay_Color) { 230,  50,  50, 255 }
#define FONT_COLOR_LIGHT           (Clay_Color) { 255, 255, 255, 255 }
#define COLOR_BG1                  (Clay_Color) {  42,  37,  36, 255 }
#define COLOR_BG2                  (Clay_Color) {  62,  57,  56, 255 }
#define COLOR_BASIC_BUTTON         (Clay_Color) {  70,  70,  70, 255 }
#define COLOR_BASIC_BUTTON_HOVERED (Clay_Color) { 100, 100, 100, 255 }

Image image_gradient_magnitude(Image img) {
    Color *pixels = LoadImageColors(img);
    Vector4 *fp_pixels = (Vector4 *) RL_CALLOC(img.height*img.width, sizeof(Vector4));
    for (int i = 0; i < (img.height*img.width); i++) {
        fp_pixels[i].x = pixels[i].r / 255.0f;
        fp_pixels[i].y = pixels[i].g / 255.0f;
        fp_pixels[i].z = pixels[i].b / 255.0f;
        fp_pixels[i].w = pixels[i].a / 255.0f;
    }

    float   *magnitude  = (float   *) malloc(img.width*img.height * sizeof(float));
    Vector3 *gx         = (Vector3 *) malloc(img.height*img.width * sizeof(Vector3));
    Vector3 *gy         = (Vector3 *) malloc(img.height*img.width * sizeof(Vector3));
    Vector3 *tmp_buffer = (Vector3 *) malloc(img.height*img.width * sizeof(Vector3));

    // gx
    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            int self_idx  = y*img.width + x;
            int left_idx  = (x > 0)           ? self_idx - 1 : self_idx;
            int right_idx = (x < img.width-1) ? self_idx + 1 : self_idx;

            float r       = fp_pixels[self_idx].x;
            float r_left  = fp_pixels[left_idx].x;
            float r_right = fp_pixels[right_idx].x;

            float g       = fp_pixels[self_idx].y;
            float g_left  = fp_pixels[left_idx].y;
            float g_right = fp_pixels[right_idx].y;

            float b       = fp_pixels[self_idx].z;
            float b_left  = fp_pixels[left_idx].z;
            float b_right = fp_pixels[right_idx].z;

            tmp_buffer[self_idx].x = r_left - r_right;
            tmp_buffer[self_idx].y = g_left - g_right;
            tmp_buffer[self_idx].z = b_left - b_right;
        }
    }
    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            int self_idx  = y*img.width + x;
            int up_idx  =  (y > 0)            ? self_idx - 1*img.width : self_idx;
            int down_idx = (y < img.height-1) ? self_idx + 1*img.width : self_idx;

            float r      = tmp_buffer[self_idx].x;
            float r_up   = tmp_buffer[up_idx].x;
            float r_down = tmp_buffer[down_idx].x;

            float g      = tmp_buffer[self_idx].y;
            float g_up   = tmp_buffer[up_idx].y;
            float g_down = tmp_buffer[down_idx].y;

            float b      = tmp_buffer[self_idx].z;
            float b_up   = tmp_buffer[up_idx].z;
            float b_down = tmp_buffer[down_idx].z;

            gx[self_idx].x = r_up + 2*r + r_down;
            gx[self_idx].y = g_up + 2*g + g_down;
            gx[self_idx].z = b_up + 2*b + b_down;
        }
    }

    // gy
    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            int self_idx  = y*img.width + x;
            int left_idx  = (x > 0)           ? self_idx - 1 : self_idx;
            int right_idx = (x < img.width-1) ? self_idx + 1 : self_idx;

            float r       = fp_pixels[self_idx].x;
            float r_left  = fp_pixels[left_idx].x;
            float r_right = fp_pixels[right_idx].x;

            float g       = fp_pixels[self_idx].y;
            float g_left  = fp_pixels[left_idx].y;
            float g_right = fp_pixels[right_idx].y;

            float b       = fp_pixels[self_idx].z;
            float b_left  = fp_pixels[left_idx].z;
            float b_right = fp_pixels[right_idx].z;

            tmp_buffer[self_idx].x = r_left + 2*r + r_right;
            tmp_buffer[self_idx].y = g_left + 2*g + g_right;
            tmp_buffer[self_idx].z = b_left + 2*b + b_right;
        }
    }
    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            int self_idx  = y*img.width + x;
            int up_idx  =  (y > 0)            ? self_idx - 1*img.width : self_idx;
            int down_idx = (y < img.height-1) ? self_idx + 1*img.width : self_idx;

            float r      = tmp_buffer[self_idx].x;
            float r_up   = tmp_buffer[up_idx].x;
            float r_down = tmp_buffer[down_idx].x;

            float g      = tmp_buffer[self_idx].y;
            float g_up   = tmp_buffer[up_idx].y;
            float g_down = tmp_buffer[down_idx].y;

            float b      = tmp_buffer[self_idx].z;
            float b_up   = tmp_buffer[up_idx].z;
            float b_down = tmp_buffer[down_idx].z;

            gy[self_idx].x = r_up - r_down;
            gy[self_idx].y = g_up - g_down;
            gy[self_idx].z = b_up - b_down;
        }
    }

    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            int idx = y*img.width + x;
            Vector3 x_grads = gx[idx];
            Vector3 y_grads = gy[idx];
            magnitude[idx] = sqrt(
                x_grads.x*x_grads.x + x_grads.y*x_grads.y + x_grads.z*x_grads.z +
                y_grads.x*y_grads.x + y_grads.y*y_grads.y + y_grads.z*y_grads.z
            );
        }
    }


    unsigned char* output_pixels = malloc(img.width * img.height);
    float max_f = 0.0f;
    for (int i = 0; i < img.width * img.height; i++) {
        max_f = fmax(max_f, magnitude[i]);
    }

    if (max_f > 0.0f) {
        float inv_max = 255.0f / max_f;

        for (int i = 0; i < img.width * img.height; i++) {
            output_pixels[i] = (unsigned char)(magnitude[i] * inv_max);
        }
    } else {
        memset(output_pixels, 0, img.width * img.height);
    }

    // TODO check the proper way of passing Image.data
    // Image output = {
    //     .data = output_pixels,
    //     .width = img.width,
    //     .height = img.height,
    //     .format = PIXELFORMAT_UNCOMPRESSED_GRAYSCALE
    // };
    Color *rgba_pixels = malloc(img.width * img.height * sizeof(Color));
    for (int i = 0; i < img.width * img.height; i++) {
        unsigned char v = output_pixels[i];

        rgba_pixels[i] = (Color) {
            .r = v,
            .g = v,
            .b = v,
            .a = 255
        };
    }
    Image output = {
        .data = rgba_pixels,
        .width = img.width,
        .height = img.height,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };

    free(output_pixels);
    free(tmp_buffer);
    free(gx);
    free(gy);
    free(magnitude);
    RL_FREE(fp_pixels);
    UnloadImageColors(pixels);

    return output;
}

// TODO this is fucked, i think there is some kind of integer overflow somewhere
Image build_energy_map_vertical(Image magnitudes) {
    Image mags_gs = ImageCopy(magnitudes);
    ImageColorGrayscale(&mags_gs);

    float *energy_map = (float *) malloc(magnitudes.width*magnitudes.height * sizeof(float));

    unsigned char *mags = (unsigned char *) mags_gs.data;
    // populate first row
    for (int x = 0; x < magnitudes.width; ++x) {
        energy_map[x] = (float) mags[x];
    }

    for (int y = 1; y < magnitudes.height; ++y) {
        // first element of row
        energy_map[y*magnitudes.width]         = (float) mags[y*magnitudes.width] + MIN((float) energy_map[(y - 1)*magnitudes.width], (float) energy_map[(y - 1)*magnitudes.width + 1]);
        // last element of row
        energy_map[(y+1)*magnitudes.width - 1] = (float) mags[y*magnitudes.width] + MIN((float) energy_map[(y - 1)*magnitudes.width - 1], (float) energy_map[(y - 1)*magnitudes.width]);
        for (int x = 0; x < magnitudes.width; ++x) {
            int self_idx = y*magnitudes.width + x;
            unsigned char top_left  = (float) energy_map[self_idx - magnitudes.width - 1];
            unsigned char top       = (float) energy_map[self_idx - magnitudes.width];
            unsigned char top_right = (float) energy_map[self_idx - magnitudes.width + 1];

            unsigned char min = MIN(top_left, top);
            min = MIN(min, top_right);
            
            energy_map[self_idx] = mags[self_idx] + min;
        }
    }

    unsigned char* output_pixels = malloc(magnitudes.width * magnitudes.height);
    float max_f = 0.0f;
    for (int i = 0; i < magnitudes.width * magnitudes.height; i++) {
        max_f = fmax(max_f, energy_map[i]);
    }

    if (max_f > 0.0f) {
        float inv_max = 255.0f / max_f;

        for (int i = 0; i < magnitudes.width * magnitudes.height; i++) {
            output_pixels[i] = (unsigned char)(energy_map[i] * inv_max);
        }
    } else {
        memset(output_pixels, 0, magnitudes.width * magnitudes.height);
    }

    // TODO check the proper way of passing Image.data
    // Image output = {
    //     .data = output_pixels,
    //     .width = img.width,
    //     .height = img.height,
    //     .format = PIXELFORMAT_UNCOMPRESSED_GRAYSCALE
    // };
    Color *rgba_pixels = malloc(magnitudes.width * magnitudes.height * sizeof(Color));
    for (int i = 0; i < magnitudes.width * magnitudes.height; i++) {
        unsigned char v = output_pixels[i];

        rgba_pixels[i] = (Color) {
            .r = v,
            .g = v,
            .b = v,
            .a = 255
        };
    }
    Image output = {
        .data = rgba_pixels,
        .width = magnitudes.width,
        .height = magnitudes.height,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };

    return output;
}

Image seam_carve_vertical(Image img) {
    Image magnitudes = image_gradient_magnitude(img);

    return img;
}

Image img = {0};
Image magnitudes = {0};
Texture2D img_texture = {0};

void HandleClayErrors(Clay_ErrorData errorData) {
    printf("%s", errorData.errorText.chars);
}

typedef void (*ButtonCallback)(Clay_ElementId elementId, Clay_PointerData pointerData, void *userData);

void handle_blur_button(Clay_ElementId elementId, Clay_PointerData pointerData, void *userData) {
    if (pointerData.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME) return;
    if (img.data == NULL) return;

    ImageBlurGaussian(&img, 4);
    UnloadTexture(img_texture);
    img_texture = LoadTextureFromImage(magnitudes);
}

void handle_magnitudes_button(Clay_ElementId elementId, Clay_PointerData pointerData, void *userData) {
    if (pointerData.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME) return;
    if (img.data == NULL) return;

    magnitudes = image_gradient_magnitude(img);
    UnloadTexture(img_texture);
    img_texture = LoadTextureFromImage(magnitudes);
}

void handle_energy_map_button(Clay_ElementId elementId, Clay_PointerData pointerData, void *userData) {
    if (pointerData.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME) return;
    if (img.data == NULL) return;

    magnitudes = image_gradient_magnitude(img);
    Image energy_map = build_energy_map_vertical(magnitudes);

    UnloadTexture(img_texture);
    img_texture = LoadTextureFromImage(energy_map);
}

void handle_open_image_button(Clay_ElementId elementId, Clay_PointerData pointerData, void *userData) {
    if (pointerData.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME) return;
	char const *acceptable_image_file_extensions[4] = {"*.jpg", "*.jpeg", "*.png", "*.bmp"};
    char *filepath = tinyfd_openFileDialog("Choose image", "./", 1, acceptable_image_file_extensions, NULL, 0);
    if (filepath == NULL) {
        return;
    }
    printf("%s\n", filepath);
    img = LoadImage(filepath);
    img_texture = LoadTextureFromImage(img);
}

void basic_button(Clay_ElementId id, Clay_String text, ButtonCallback callback) {
    CLAY(id, {
        .layout = {
            .padding = {8, 8, 2, 2},
            .childAlignment = { .y = CLAY_ALIGN_Y_CENTER },
            .childGap = 4,
        },
        .cornerRadius = CLAY_CORNER_RADIUS(4),
        .backgroundColor = Clay_Hovered() ? COLOR_BASIC_BUTTON_HOVERED : COLOR_BASIC_BUTTON,
    }) {
        Clay_OnHover(callback, 0);
        CLAY_TEXT(text, {
            .fontSize = 24,
            .textColor = FONT_COLOR_LIGHT
        });
    }
}

int main(void) {
    uint64_t totalMemorySize = Clay_MinMemorySize();
    Clay_Arena clayMemory = Clay_CreateArenaWithCapacityAndMemory(totalMemorySize, malloc(totalMemorySize));
    Clay_Initialize(clayMemory, (Clay_Dimensions) { (float)GetScreenWidth(), (float)GetScreenHeight() }, (Clay_ErrorHandler) { HandleClayErrors, 0 });
    Clay_Raylib_Initialize(INITIAL_SCREEN_WIDTH, INITIAL_SCREEN_HEIGHT, "Clay - Raylib Renderer Example", FLAG_WINDOW_RESIZABLE);
    SetExitKey(KEY_NULL);
    SetTargetFPS(144);

    Font fonts[2];
    fonts[FONT_ID_BODY_24] = LoadFontEx("resources/Roboto-Regular.ttf", 48, 0, 400);
	SetTextureFilter(fonts[FONT_ID_BODY_24].texture, TEXTURE_FILTER_BILINEAR);
    fonts[FONT_ID_BODY_16] = LoadFontEx("resources/Roboto-Regular.ttf", 32, 0, 400);
    SetTextureFilter(fonts[FONT_ID_BODY_16].texture, TEXTURE_FILTER_BILINEAR);
    Clay_SetMeasureTextFunction(Raylib_MeasureText, fonts);

    while (!WindowShouldClose()) {
        Clay_SetLayoutDimensions((Clay_Dimensions) { GetScreenWidth(), GetScreenHeight() });
        Vector2 mouse_position = GetMousePosition();
        bool is_mouse_0_down = IsMouseButtonDown(0);
        float dt = GetFrameTime();
        Vector2 mouse_wheel_move = GetMouseWheelMoveV();
        Clay_SetPointerState((Clay_Vector2) { mouse_position.x, mouse_position.y }, is_mouse_0_down);
        Clay_UpdateScrollContainers(true, (Clay_Vector2) { mouse_wheel_move.x, mouse_wheel_move.y }, dt);

        Clay_BeginLayout();

        CLAY(CLAY_ID("OuterContainer"), {
            .layout = {
                .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                .padding = CLAY_PADDING_ALL(16),
                .childGap = 16,
                .layoutDirection = CLAY_TOP_TO_BOTTOM,
            },
            .backgroundColor = COLOR_BG1,
        }) {
            CLAY(CLAY_ID("Navbar"), {
                .layout = {
                    .layoutDirection = CLAY_LEFT_TO_RIGHT,
                    .sizing = { .width = CLAY_SIZING_GROW(0) },
                    .childAlignment = { .y = CLAY_ALIGN_Y_CENTER },
                    .childGap = 16,
                }
            }) {
                basic_button(CLAY_ID("OpenImageButton"), CLAY_STRING("Open Image"), handle_open_image_button);
                if (img.data != NULL) {
                    basic_button(CLAY_ID("BlurButton"), CLAY_STRING("Blur Image"), handle_blur_button);
                    basic_button(CLAY_ID("MagnitudesButton"), CLAY_STRING("View Magnitudes"), handle_magnitudes_button);
                    basic_button(CLAY_ID("EnergyMapButton"), CLAY_STRING("View Energy Map"), handle_energy_map_button);
                }
            }
            CLAY(CLAY_ID("ImageSlot"), {
                .layout = {
                    .layoutDirection = CLAY_LEFT_TO_RIGHT,
                    .sizing = { .width = CLAY_SIZING_GROW(0), .height = CLAY_SIZING_GROW(0) },
                    .childGap = 4,
                    .padding = CLAY_PADDING_ALL(10),
                    .childAlignment = {.x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER },
                },
                .cornerRadius = 8,
                .backgroundColor = COLOR_BG2,
            }) {
                if (img.data != NULL) {
                    CLAY(CLAY_ID("OriginalImage"), {
                        .image = { .imageData = &img_texture },
                        .aspectRatio = (float)(img.width) / img.height,
                        .layout = {
                            .sizing = {.width = CLAY_SIZING_GROW(0), .height = CLAY_SIZING_GROW(0) },
                        },
                    }) {}
                }
            }
        }

        Clay_RenderCommandArray renderCommands = Clay_EndLayout(dt);
        Clay_Raylib_Render(renderCommands, fonts);
    }
}
