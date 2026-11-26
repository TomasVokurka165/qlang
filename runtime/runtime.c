#include <stdio.h>

void q_print_int(int value) {
    printf("%d\n", value);
}
void q_print_long(long long value) {
    printf("%lld\n", value);
}
void q_print_char(char value) {
    printf("%c\n", value);
}
void q_print_bool(int value) {
    printf("%s", value ? "true" : "false");
}
void q_print_float(float value) {
    printf("%f\n", value);
}
void q_print_double(double value) {
    printf("%f\n", value);
}
void q_print_uint(unsigned int value) {
    printf("%u\n", value);
}
void q_print_ulong(unsigned long long value) {
    printf("%llu\n", value);
}