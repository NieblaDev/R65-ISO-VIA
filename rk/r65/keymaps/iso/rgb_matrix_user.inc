RGB_MATRIX_EFFECT(APAGA_AL_TOCAR)
#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// Al pulsar una tecla
#define APAGADO_MS   1200    // tiempo que la tecla queda apagada
#define RECUPERA_MS  1000    // tiempo que tarda en volver a encender

// Ola de inactividad
#define IDLE_MS      20000  // inactividad antes de la primera ola (20 s)
#define WAVE_EVERY   15000  // cada cuánto se repite (15 s)
#define WAVE_MS      2500   // lo que tarda en cruzar el teclado (2.5 s)
#define WAVE_WIDTH   40     // ancho de la ola (el teclado mide 0 a 224)

static bool APAGA_AL_TOCAR(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t count = g_last_hit_tracker.count;

    // Posición de la ola de apagado (fuera del teclado si no hay ola)
    int16_t wave_pos = -1000;
    uint32_t idle = last_input_activity_elapsed();
    if (idle >= IDLE_MS) {
        uint32_t t = (idle - IDLE_MS) % WAVE_EVERY;
        if (t < WAVE_MS) {
            wave_pos = (int32_t)t * (224 + 2 * WAVE_WIDTH) / WAVE_MS - WAVE_WIDTH;
        }
    }

    for (uint8_t i = led_min; i < led_max; i++) {
        // 1. Efecto de la pulsación (0 = apagado, 255 = encendido)
        uint16_t tick = UINT16_MAX;
        for (int8_t j = count - 1; j >= 0; j--) {
            if (g_last_hit_tracker.index[j] == i) {
                tick = g_last_hit_tracker.tick[j];
                break;
            }
        }
        uint32_t factor_tecla = 255;
        if (tick < APAGADO_MS) {
            factor_tecla = 0;
        } else if (tick < APAGADO_MS + RECUPERA_MS) {
            factor_tecla = 255UL * (tick - APAGADO_MS) / RECUPERA_MS;
        }

        // 2. Efecto de la ola (0 en el centro de la ola, 255 fuera de ella)
        uint32_t factor_ola = 255;
        int16_t d = (int16_t)g_led_config.point[i].x - wave_pos;
        if (d < 0) d = -d;
        if (d < WAVE_WIDTH) {
            factor_ola = (uint32_t)d * 255 / WAVE_WIDTH;
        }

        HSV hsv = rgb_matrix_config.hsv;   // el color y brillo que tengas elegidos
        hsv.v = (uint32_t)rgb_matrix_config.hsv.v * factor_tecla / 255 * factor_ola / 255;

        RGB rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

#endif
