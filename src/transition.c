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

#include <limits.h>
#include <p101_transition/transition.h>

enum
{
    P101_TRANSITION_MINIMUM_CAPACITY = 8,
    P101_TRANSITION_HASH_KEY_SHIFT   = 32,
    P101_TRANSITION_HASH_SHIFT_ONE   = 30,
    P101_TRANSITION_HASH_SHIFT_TWO   = 27,
    P101_TRANSITION_HASH_SHIFT_THREE = 31
};

static uint64_t transition_hash(p101_transition_id state, p101_transition_id event);
static uint64_t transition_wrapping_multiply(uint64_t left, uint64_t right);
static void     transition_result_clear(struct p101_transition_result *result);

size_t p101_transition_table_capacity(size_t rule_count)
{
    size_t p101_single_result_;
    size_t capacity;

    capacity = P101_TRANSITION_MINIMUM_CAPACITY;
    while(rule_count > capacity / 2U)
    {
        if(capacity > SIZE_MAX / 2U)
        {
            capacity = 0U;
            break;
        }
        capacity *= 2U;
    }
    p101_single_result_ = capacity;

    return p101_single_result_;
}

p101_transition_status p101_transition_table_initialize(struct p101_transition_table *table, const struct p101_transition_rule rules[], size_t rule_count, struct p101_transition_slot slots[], size_t capacity)
{
    p101_transition_status p101_single_result_;
    size_t                 required_capacity;

    p101_single_result_ = P101_TRANSITION_INVALID_ARGUMENT;
    if(table == NULL || rules == NULL || rule_count == 0U || slots == NULL)
    {
        goto p101_single_exit_;
    }

    required_capacity = p101_transition_table_capacity(rule_count);
    if(required_capacity == 0U || capacity < required_capacity)
    {
        p101_single_result_ = P101_TRANSITION_INSUFFICIENT_CAPACITY;
        goto p101_single_exit_;
    }
    if((capacity & (capacity - 1U)) != 0U)
    {
        goto p101_single_exit_;
    }

    for(size_t index = 0U; index < capacity; index++)
    {
        slots[index].rule_index = 0U;
        slots[index].occupied   = false;
    }

    for(size_t rule_index = 0U; rule_index < rule_count; rule_index++)
    {
        uint64_t hash;
        size_t   slot_index;

        hash       = transition_hash(rules[rule_index].state, rules[rule_index].event);
        slot_index = (size_t)hash & (capacity - 1U);
        for(size_t probes = 0U; probes < capacity; probes++)
        {
            struct p101_transition_slot *slot;

            slot = &slots[slot_index];
            if(!slot->occupied)
            {
                slot->rule_index = rule_index;
                slot->occupied   = true;
                break;
            }
            if(rules[slot->rule_index].state == rules[rule_index].state && rules[slot->rule_index].event == rules[rule_index].event)
            {
                p101_single_result_ = P101_TRANSITION_DUPLICATE_RULE;
                goto p101_single_exit_;
            }
            slot_index = (slot_index + 1U) & (capacity - 1U);
        }
    }

    table->rules        = rules;
    table->slots        = slots;
    table->rule_count   = rule_count;
    table->capacity     = capacity;
    p101_single_result_ = P101_TRANSITION_OK;

p101_single_exit_:
    return p101_single_result_;
}

p101_transition_status p101_transition_rules_find(const struct p101_transition_rule rules[], size_t rule_count, p101_transition_id state, p101_transition_id event, struct p101_transition_result *result)
{
    p101_transition_status p101_single_result_;

    p101_single_result_ = P101_TRANSITION_INVALID_ARGUMENT;
    transition_result_clear(result);
    if(rules == NULL || rule_count == 0U || result == NULL)
    {
        goto p101_single_exit_;
    }

    p101_single_result_ = P101_TRANSITION_NOT_FOUND;
    for(size_t index = 0U; index < rule_count; index++)
    {
        result->probes++;
        if(rules[index].state == state && rules[index].event == event)
        {
            result->rule        = &rules[index];
            result->rule_index  = index;
            p101_single_result_ = P101_TRANSITION_OK;
            break;
        }
    }

p101_single_exit_:
    return p101_single_result_;
}

p101_transition_status p101_transition_table_find(const struct p101_transition_table *table, p101_transition_id state, p101_transition_id event, struct p101_transition_result *result)
{
    p101_transition_status p101_single_result_;
    uint64_t               hash;
    size_t                 slot_index;

    p101_single_result_ = P101_TRANSITION_INVALID_ARGUMENT;
    transition_result_clear(result);
    if(table == NULL || table->rules == NULL || table->slots == NULL || table->rule_count == 0U || table->capacity == 0U || result == NULL)
    {
        goto p101_single_exit_;
    }

    p101_single_result_ = P101_TRANSITION_NOT_FOUND;
    hash                = transition_hash(state, event);
    slot_index          = (size_t)hash & (table->capacity - 1U);
    for(size_t probes = 0U; probes < table->capacity; probes++)
    {
        const struct p101_transition_rule *rule;
        const struct p101_transition_slot *slot;

        result->probes++;
        slot = &table->slots[slot_index];
        if(!slot->occupied)
        {
            break;
        }
        if(slot->rule_index >= table->rule_count)
        {
            p101_single_result_ = P101_TRANSITION_INVALID_ARGUMENT;
            break;
        }
        rule = &table->rules[slot->rule_index];
        if(rule->state == state && rule->event == event)
        {
            result->rule        = rule;
            result->rule_index  = slot->rule_index;
            p101_single_result_ = P101_TRANSITION_OK;
            break;
        }
        slot_index = (slot_index + 1U) & (table->capacity - 1U);
    }

p101_single_exit_:
    return p101_single_result_;
}

static uint64_t transition_hash(p101_transition_id state, p101_transition_id event)
{
    uint64_t hash;

    hash = ((uint64_t)(uint32_t)state << P101_TRANSITION_HASH_KEY_SHIFT) | (uint64_t)(uint32_t)event;
    hash ^= hash >> P101_TRANSITION_HASH_SHIFT_ONE;
    hash = transition_wrapping_multiply(hash, UINT64_C(0xbf58476d1ce4e5b9));
    hash ^= hash >> P101_TRANSITION_HASH_SHIFT_TWO;
    hash = transition_wrapping_multiply(hash, UINT64_C(0x94d049bb133111eb));
    hash ^= hash >> P101_TRANSITION_HASH_SHIFT_THREE;

    return hash;
}

static uint64_t transition_wrapping_multiply(uint64_t left, uint64_t right)
{
    uint64_t product;
    bool     overflowed;

    overflowed = __builtin_mul_overflow(left, right, &product);
    (void)overflowed;

    return product;
}

static void transition_result_clear(struct p101_transition_result *result)
{
    if(result != NULL)
    {
        result->rule       = NULL;
        result->rule_index = 0U;
        result->probes     = 0U;
    }
}
