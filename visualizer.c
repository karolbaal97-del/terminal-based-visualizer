#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <string.h>
#include <pulse/simple.h>

int main() {
    // Сначала ищем Bluetooth-монитор
    FILE *fp = popen("pactl list sources short | grep 'bluez_output.*monitor' | head -1 | awk '{print $2}'", "r");
    char monitor[256] = {0};
    
    if (fp && fgets(monitor, sizeof(monitor), fp)) {
        monitor[strcspn(monitor, "\n")] = 0;
        pclose(fp);
        printf("Найден Bluetooth: %s\n", monitor);
    } else {
        // Если Bluetooth не найден, ищем обычный монитор
        if (fp) pclose(fp);
        fp = popen("pactl list sources short | grep '.monitor' | head -1 | awk '{print $2}'", "r");
        if (fp && fgets(monitor, sizeof(monitor), fp)) {
            monitor[strcspn(monitor, "\n")] = 0;
            pclose(fp);
            printf("Найден обычный монитор: %s\n", monitor);
        } else {
            printf("Не удалось найти монитор звука!\n");
            return 1;
        }
    }
    
    pa_sample_spec ss = {
        .format = PA_SAMPLE_FLOAT32LE,
        .rate = 44100,
        .channels = 1
    };
    
    pa_simple *pa = pa_simple_new(NULL, "myviz", PA_STREAM_RECORD,
                                   monitor, "record", &ss, NULL, NULL, NULL);
    
    if (!pa) {
        printf("Ошибка подключения!\n");
        return 1;
    }
    
    float buffer[256];
    float smoothed_amp = 0;
    float alpha = 0.3;
    float gain = 5.0;
    
    printf("\n=== ВИЗУАЛИЗАТОР BLUETOOTH ЗВУКА ===\n");
    printf("Включи Spotify в наушниках!\n");
    printf("Нажми Ctrl+C для выхода.\n\n");
    
    while (1) {
        pa_simple_read(pa, buffer, sizeof(buffer), NULL);
        
        float max_amp = 0;
        for (int i = 0; i < 256; i++) {
            float abs_val = fabsf(buffer[i]);
            if (abs_val > max_amp) max_amp = abs_val;
        }
        
        smoothed_amp = smoothed_amp * (1 - alpha) + max_amp * alpha;
        
        float boosted = smoothed_amp * gain;
        if (boosted > 1.0) boosted = 1.0;
        
        int percent = (int)(boosted * 100);
        if (percent > 100) percent = 100;
        
        int bars = (int)(boosted * 50);
        if (bars > 50) bars = 50;
        
        // Цветная полоска
        if (percent > 70)
            printf("\r[\033[31m");
        else if (percent > 30)
            printf("\r[\033[33m");
        else
            printf("\r[\033[32m");
        
        for (int b = 0; b < bars; b++) printf("█");
        printf("\033[0m");
        for (int b = bars; b < 50; b++) printf(" ");
        printf("] %3d%%", percent);
        fflush(stdout);
        
        usleep(20000);
    }
    
    pa_simple_free(pa);
    return 0;
}
