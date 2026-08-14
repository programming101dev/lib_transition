#include <p101_transition/transition.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    struct p101_transition_rule   rules[8];
    struct p101_transition_slot   slots[16];
    struct p101_transition_table  table;
    struct p101_transition_result result;
    p101_transition_status        status;
    size_t                        rule_count;

    rule_count = size / sizeof(rules[0]);
    if(rule_count > 8U)
    {
        rule_count = 8U;
    }
    if(rule_count > 0U)
    {
        memcpy(rules, data, rule_count * sizeof(rules[0]));
        status = p101_transition_table_initialize(&table, rules, rule_count, slots, 16U);
        if(status == P101_TRANSITION_OK)
        {
            status = p101_transition_table_find(&table, rules[0].state, rules[0].event, &result);
            (void)status;
        }
    }

    return 0;
}
