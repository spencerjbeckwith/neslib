#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

extern unsigned char inputs_held[2];
extern unsigned char inputs_pressed[2];
extern unsigned char inputs_released[2];
extern unsigned char inputs_previous[2];

#pragma zpsym("inputs_held")
#pragma zpsym("inputs_pressed")
#pragma zpsym("inputs_released")
#pragma zpsym("inputs_previous")

void init_input(void);
void read_input(void);

static bool startswith(const char *string, const char *prefix) {
  int c = strncmp(string, prefix, strlen(prefix));
  return c == 0;
}

int player_count;
int i;

int main(int argc, char *argv[]) {
  const char *config = argc > 1 ? argv[1] : "?";
  printf("Test case: %s\n", config);

  if (startswith(config, "1P")) {
    player_count = 1;
  } else if (startswith(config, "2P")) {
    player_count = 2;
  } else {
    printf("Unrecognized config!\n");
    return 1;
  }

  // Check init
  for (i = 0; i < player_count; i++) {
    inputs_held[i] = 0xaa;
    inputs_pressed[i] = 0xbb;
    inputs_released[i] = 0xcc;
    inputs_previous[i] = 0xdd;
  }
  init_input();
  for (i = 0; i < player_count; i++) {
    assert(inputs_held[i] == 0);
    assert(inputs_pressed[i] == 0);
    assert(inputs_released[i] == 0);
    assert(inputs_previous[i] == 0);
  }

  // Must unset RAM for upcoming P2 check
  *(unsigned char *)0x4017 = 0;

  // Check 1P release logic
  inputs_previous[0] = 0x5a;
  read_input();
  assert(inputs_released[0] == 0x5a);
  assert(inputs_pressed[0] == 0);
  assert(inputs_previous[0] == 0);

  // Check 2P press logic
  if (player_count == 2) {
    *(unsigned char *)0x4017 = 1;
    read_input();
    assert(inputs_pressed[1] == 0xff);
    assert(inputs_held[1] == 0xff);
    read_input();
    assert(inputs_pressed[1] == 0);
    assert(inputs_held[1] == 0xff);
    *(unsigned char *)0x4017 = 0;
    read_input();
    assert(inputs_pressed[1] == 0);
    assert(inputs_held[1] == 0);
    assert(inputs_released[1] == 0xff);
    read_input();
    assert(inputs_released[1] == 0);
  }

  printf("All checks passed!\n");
  return 0;
}