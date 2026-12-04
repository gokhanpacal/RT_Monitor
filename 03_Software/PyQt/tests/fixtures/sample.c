/* RT_Monitor test firmware: every supported variable kind with known initial values.
 * Rebuild with tests/fixtures/build.ps1 */
#include <stdint.h>
#include <stdbool.h>

typedef enum { MODE_IDLE = 0, MODE_RUN = 1, MODE_FAULT = 2 } Mode_t;

typedef struct {
    float kp, ki, kd;
    int32_t integral;
} Pid_t;

typedef struct {
    uint8_t  a : 3;
    uint8_t  b : 5;
    uint16_t c : 10;
    int16_t  d : 6;
    uint32_t e : 1;
} Flags_t;

typedef struct {
    Pid_t    pid;
    Mode_t   mode;
    uint16_t samples[4];
    Flags_t  flags;
    union {
        uint32_t word;
        uint8_t  bytes[4];
    };
    struct {
        int8_t x, y;
    } pos;
} Motor_t;

volatile uint8_t  g_u8   = 200;
volatile int8_t   g_i8   = -100;
volatile uint16_t g_u16  = 60000;
volatile int16_t  g_i16  = -30000;
volatile uint32_t g_u32  = 4000000000u;
volatile int32_t  g_i32  = -2000000000;
volatile uint64_t g_u64  = 0x123456789ABCDEF0ull;
volatile int64_t  g_i64  = -1234567890123ll;
volatile float    g_f32  = 3.14159f;
volatile double   g_f64  = -2.718281828459045;
volatile bool     g_bool = true;
volatile Mode_t   g_mode = MODE_FAULT;

int16_t g_matrix[2][3] = { { 1, -2, 3 }, { -4, 5, -6 } };

Motor_t g_motor = {
    .pid     = { 1.5f, 0.25f, -0.125f, -42 },
    .mode    = MODE_RUN,
    .samples = { 10, 20, 30, 40 },
    .flags   = { 5, 17, 1000, -20, 1 },
    .word    = 0xA1B2C3D4u,
    .pos     = { -7, 8 },
};

uint32_t  g_bss_counter;
uint32_t *g_ptr = &g_bss_counter;

static uint32_t s_file_static = 77;

uint32_t tick(void)
{
    static uint32_t s_calls = 5;
    return ++s_calls + s_file_static;
}

int main(void)
{
    for (;;) {
        g_bss_counter += tick();
    }
}
