#include <stdio.h>

extern unsigned char inputs_held;
extern unsigned char inputs_pressed;
extern unsigned char inputs_released;

#pragma zpsym("inputs_held")
#pragma zpsym("inputs_pressed")
#pragma zpsym("inputs_released")

void init_input(void);
void read_input(void);

int main(int argc, char *argv[]) {
    const char *config = argc > 1 ? argv[1] : "?";
    printf("Test case: %s\n", config);

    init_input();

    return 0;
}