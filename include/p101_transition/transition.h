/*
 * Copyright 2021-2026 D'Arcy Smith.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef P101_TRANSITION_TRANSITION_H
#define P101_TRANSITION_TRANSITION_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

    typedef int32_t p101_transition_id;

    struct p101_transition_rule
    {
        p101_transition_id state;
        p101_transition_id event;
        p101_transition_id next_state;
        size_t             value;
    };

    struct p101_transition_slot
    {
        size_t rule_index;
        bool   occupied;
    };

    struct p101_transition_table
    {
        const struct p101_transition_rule *rules;
        struct p101_transition_slot       *slots;
        size_t                             rule_count;
        size_t                             capacity;
    };

    struct p101_transition_result
    {
        const struct p101_transition_rule *rule;
        size_t                             rule_index;
        size_t                             probes;
    };

    typedef enum
    {
        P101_TRANSITION_OK = 0,
        P101_TRANSITION_NOT_FOUND,
        P101_TRANSITION_INVALID_ARGUMENT,
        P101_TRANSITION_INSUFFICIENT_CAPACITY,
        P101_TRANSITION_DUPLICATE_RULE
    } p101_transition_status;

    size_t                 p101_transition_table_capacity(size_t rule_count);
    p101_transition_status p101_transition_table_initialize(struct p101_transition_table *table, const struct p101_transition_rule rules[], size_t rule_count, struct p101_transition_slot slots[], size_t capacity);
    p101_transition_status p101_transition_rules_find(const struct p101_transition_rule rules[], size_t rule_count, p101_transition_id state, p101_transition_id event, struct p101_transition_result *result);
    p101_transition_status p101_transition_table_find(const struct p101_transition_table *table, p101_transition_id state, p101_transition_id event, struct p101_transition_result *result);

#ifdef __cplusplus
}
#endif

#endif
