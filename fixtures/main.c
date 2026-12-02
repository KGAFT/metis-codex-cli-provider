/* Deliberate memory-safety defects for static analysis. The cases are dormant. */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int label_initial(void)
{
    char label[8];

    strcpy(label, "sample-label");
    return label[0];
}

unsigned char initialize_slots(void)
{
    unsigned char slots[8];

    for (size_t i = 0; i <= sizeof(slots); ++i) {
        slots[i] = (unsigned char)i;
    }
    return slots[7];
}

uint32_t copy_measurements(void)
{
    const uint32_t samples[] = {12, 24, 36, 48};
    const size_t count = sizeof(samples) / sizeof(samples[0]);
    uint32_t *copy = malloc(count);

    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, samples, sizeof(samples));
    uint32_t first = copy[0];
    free(copy);
    return first;
}

int sample_at_end(void)
{
    const int samples[] = {3, 5, 8, 13};

    return samples[sizeof(samples) / sizeof(samples[0])];
}

int released_id(void)
{
    int *id = malloc(sizeof(*id));

    if (id == NULL) {
        return 0;
    }
    *id = 42;
    free(id);
    return *id;
}

void discard_buffer(void)
{
    char *buffer = malloc(16);

    if (buffer == NULL) {
        return;
    }
    free(buffer);
    free(buffer);
}

size_t label_length(void)
{
    char label[4];

    memcpy(label, "unit", sizeof(label));
    return strlen(label);
}

unsigned default_port(void)
{
    struct {
        unsigned kind;
        unsigned port;
    } settings;

    settings.kind = 1;
    return settings.port;
}

int read_setting(void)
{
    const int *setting = NULL;

    return *setting;
}

int main(void)
{
    return EXIT_SUCCESS;
}
