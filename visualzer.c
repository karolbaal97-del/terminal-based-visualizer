#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <pulse/simple.h>

int main() {
    pa_sample_spec ss = {
        .format = PA_SAMPLE_FLOAT32LE,
        .rate = 44100,
        .channels = 1
    };
    
    // ВАЖНО: используем монитор для захвата системного звука
    pa_simple *pa = pa_simple_new(
        NULL,                                          // сервер
        "myviz",                                       // имя приложения
        PA_STREAM_RECORD,                              // режим записи
        "alsa_output.pci-0000_00_1f.3.analog-stereo.monitor",  // СИСТЕМНЫЙ ЗВУК!
        "record",                                      // имя потока
        &ss,                                           // параметры звука
        NULL,                                          // карта каналов
        NULL,                                          // буфер атрибуты
        NULL                                           // код ошибки
    );
    
    if (!pa) {
        printf("Ошибка подключения! Проверь имя монитора\n");
        return 1;
    }
    
    float buffer[256];
    printf("\n=== ВИЗУАЛИЗАТОР SPOTIFY / СИСТЕМНОГО ЗВУКА ===\n");
    printf("Включи музыку погромче!\n");
    printf("Нажми Ctrl+C для выхода.\n\n");
    
    while (1) {
        pa_simple_read(pa, buffer, sizeof(buffer), NULL);
        
        float max_amp = 0;
        for (int i = 0; i < 256; i++) {
            float abs_val = fabsf(buffer[i]);
            if (abs_val > max_amp) max_amp = abs_val;
        }
        
        // Чувствительность увеличена до 50
        int bars = (int)(max_amp * 50);
        if (bars > 50) bars = 50;
        
        printf("\r[");
        for (int b = 0; b < bars; b++) printf("█");
        for (int b = bars; b < 50; b++) printf(" ");
        printf("] %5.3f", max_amp);
        fflush(stdout);
        
        usleep(20000);
    }
    
    pa_simple_free(pa);
    return 0;
}
