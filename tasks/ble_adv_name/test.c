#include "task.h"
#include <string.h>
#include "../../harness/check.h"
int main(void) {
    char n[8];
    const uint8_t a[] = {2, 0x01, 0x06, 5, 0x09, 'N', 'o', 'd', 'e'};
    CHECK(ble_adv_name(a, sizeof a, n, sizeof n) == 4 && strcmp(n, "Node") == 0);
    const uint8_t s[] = {3, 0x08, 'A', 'B'};
    CHECK(ble_adv_name(s, sizeof s, n, sizeof n) == 2 && strcmp(n, "AB") == 0);
    const uint8_t both[] = {3, 0x08, 'A', 'B', 4, 0x09, 'X', 'Y', 'Z'};
    CHECK(ble_adv_name(both, sizeof both, n, sizeof n) == 3 && strcmp(n, "XYZ") == 0);
    const uint8_t longn[] = {11, 0x09, 'a','b','c','d','e','f','g','h','i','j'};
    CHECK(ble_adv_name(longn, sizeof longn, n, sizeof n) == 7 && strlen(n) == 7);
    const uint8_t bad[] = {9, 0x09, 'a'};
    CHECK(ble_adv_name(bad, sizeof bad, n, sizeof n) == -1);
    const uint8_t none[] = {2, 0x01, 0x06};
    CHECK(ble_adv_name(none, sizeof none, n, sizeof n) == 0);
    const uint8_t term[] = {0, 5, 0x09};
    CHECK(ble_adv_name(term, sizeof term, n, sizeof n) == 0);
    DONE();
}
