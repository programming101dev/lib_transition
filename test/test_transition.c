#include <p101_transition/transition.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static int check(bool condition, int line)
{
    int status;

    status = condition ? EXIT_SUCCESS : EXIT_FAILURE;
    if(status != EXIT_SUCCESS)
    {
        fprintf(stderr, "%s:%d: error: transition contract failed\n", __FILE__, line);
    }
    return status;
}

#define CHECK(expression)                                                                                                                                                                                                                                          \
    do                                                                                                                                                                                                                                                             \
    {                                                                                                                                                                                                                                                              \
        status = check(expression, __LINE__);                                                                                                                                                                                                                      \
        if(status != EXIT_SUCCESS)                                                                                                                                                                                                                                 \
        {                                                                                                                                                                                                                                                          \
            goto done;                                                                                                                                                                                                                                             \
        }                                                                                                                                                                                                                                                          \
    } while(0)

int main(void)
{
    static const struct p101_transition_rule rules[] = {
        {1, 10, 2, 100U},
        {2, 10, 3, 200U},
        {3, 20, 1, 300U},
    };
    static const struct p101_transition_rule duplicate_rules[] = {
        {1, 10, 2, 100U},
        {1, 10, 3, 200U},
    };
    struct p101_transition_slot   slots[8];
    struct p101_transition_table  table;
    struct p101_transition_result result;
    p101_transition_status        transition_status;
    size_t                        capacity;
    int                           status;

    status   = EXIT_SUCCESS;
    capacity = p101_transition_table_capacity(3U);
    CHECK(capacity == 8U);

    transition_status = p101_transition_rules_find(rules, 3U, 2, 10, &result);
    CHECK(transition_status == P101_TRANSITION_OK);
    CHECK(result.rule != NULL);
    CHECK(result.rule->next_state == 3);
    CHECK(result.rule->value == 200U);
    CHECK(result.rule_index == 1U);
    CHECK(result.probes == 2U);

    transition_status = p101_transition_rules_find(rules, 3U, 9, 10, &result);
    CHECK(transition_status == P101_TRANSITION_NOT_FOUND);
    CHECK(result.rule == NULL);
    CHECK(result.probes == 3U);

    transition_status = p101_transition_table_initialize(&table, rules, 3U, slots, 8U);
    CHECK(transition_status == P101_TRANSITION_OK);
    transition_status = p101_transition_table_find(&table, 3, 20, &result);
    CHECK(transition_status == P101_TRANSITION_OK);
    CHECK(result.rule != NULL);
    CHECK(result.rule->next_state == 1);
    CHECK(result.rule->value == 300U);
    CHECK(result.probes > 0U);

    transition_status = p101_transition_table_find(&table, 3, 99, &result);
    CHECK(transition_status == P101_TRANSITION_NOT_FOUND);
    CHECK(result.rule == NULL);

    transition_status = p101_transition_table_initialize(&table, rules, 3U, slots, 4U);
    CHECK(transition_status == P101_TRANSITION_INSUFFICIENT_CAPACITY);
    transition_status = p101_transition_table_initialize(&table, duplicate_rules, 2U, slots, 8U);
    CHECK(transition_status == P101_TRANSITION_DUPLICATE_RULE);
    transition_status = p101_transition_table_initialize(NULL, rules, 3U, slots, 8U);
    CHECK(transition_status == P101_TRANSITION_INVALID_ARGUMENT);

done:
    return status;
}
