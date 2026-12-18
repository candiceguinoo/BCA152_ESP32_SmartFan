
#include <unity.h>

#include "fan_logic.h"
#include "fan_control.h"
#include "cloud_logic.h"

// --------------------------------------------------
// Fan logic tests

void test_fan_normalize_level(void)
{
    TEST_ASSERT_EQUAL_INT(0, fan_normalize_level(-10));
    TEST_ASSERT_EQUAL_INT(0, fan_normalize_level(0));
    TEST_ASSERT_EQUAL_INT(33, fan_normalize_level(1));
    TEST_ASSERT_EQUAL_INT(33, fan_normalize_level(33));
    TEST_ASSERT_EQUAL_INT(66, fan_normalize_level(34));
    TEST_ASSERT_EQUAL_INT(66, fan_normalize_level(66));
    TEST_ASSERT_EQUAL_INT(100, fan_normalize_level(67));
    TEST_ASSERT_EQUAL_INT(100, fan_normalize_level(100));
    TEST_ASSERT_EQUAL_INT(100, fan_normalize_level(150));
}

void test_button_level_mapping(void)
{
    TEST_ASSERT_EQUAL_INT(0, fan_get_button_level(0));
    TEST_ASSERT_EQUAL_INT(33, fan_get_button_level(1));
    TEST_ASSERT_EQUAL_INT(66, fan_get_button_level(2));
    TEST_ASSERT_EQUAL_INT(100, fan_get_button_level(3));

    TEST_ASSERT_EQUAL_INT(-1, fan_get_button_level(-1));
    TEST_ASSERT_EQUAL_INT(-1, fan_get_button_level(4));
}

void test_relay_level_mapping(void)
{
    TEST_ASSERT_EQUAL_INT(0, fan_get_relay_index(33));
    TEST_ASSERT_EQUAL_INT(1, fan_get_relay_index(66));
    TEST_ASSERT_EQUAL_INT(2, fan_get_relay_index(100));

    TEST_ASSERT_EQUAL_INT(-1, fan_get_relay_index(0));
    TEST_ASSERT_EQUAL_INT(-1, fan_get_relay_index(50));
}

void test_fan_level_validation(void)
{
    TEST_ASSERT_TRUE(fan_is_valid_level(0));
    TEST_ASSERT_TRUE(fan_is_valid_level(33));
    TEST_ASSERT_TRUE(fan_is_valid_level(66));
    TEST_ASSERT_TRUE(fan_is_valid_level(100));

    TEST_ASSERT_FALSE(fan_is_valid_level(-1));
    TEST_ASSERT_FALSE(fan_is_valid_level(50));
    TEST_ASSERT_FALSE(fan_is_valid_level(101));
}

// --------------------------------------------------
// Cloud logic tests

void test_extract_id_token(void)
{
    const char *json =
        "{\"idToken\":\"abc123\",\"expiresIn\":\"3600\"}";

    char output[64];

    TEST_ASSERT_TRUE(
        cloud_json_string(json, "idToken", output, sizeof(output))
    );

    TEST_ASSERT_EQUAL_STRING("abc123", output);
}

void test_extract_expires_in(void)
{
    const char *json = "{\"expiresIn\":\"3600\"}";
    char output[16];

    TEST_ASSERT_TRUE(
        cloud_json_string(json, "expiresIn", output, sizeof(output))
    );

    TEST_ASSERT_EQUAL_STRING("3600", output);
}

void test_missing_key(void)
{
    const char *json = "{\"idToken\":\"abc123\"}";
    char output[64];

    TEST_ASSERT_FALSE(
        cloud_json_string(json, "refreshToken", output, sizeof(output))
    );
}

void test_invalid_json(void)
{
    const char *json = "invalid json";
    char output[64];

    TEST_ASSERT_FALSE(
        cloud_json_string(json, "idToken", output, sizeof(output))
    );
}

void test_output_buffer_too_small(void)
{
    const char *json = "{\"idToken\":\"abc123\"}";
    char output[4];

    TEST_ASSERT_FALSE(
        cloud_json_string(json, "idToken", output, sizeof(output))
    );
}

void test_empty_value(void)
{
    const char *json = "{\"idToken\":\"\"}";
    char output[16];

    TEST_ASSERT_TRUE(
        cloud_json_string(json, "idToken", output, sizeof(output))
    );

    TEST_ASSERT_EQUAL_STRING("", output);
}

// --------------------------------------------------
// Main test runner

int main(int argc, char **argv)
{
    UNITY_BEGIN();

    // Fan tests
    RUN_TEST(test_fan_normalize_level);
    RUN_TEST(test_button_level_mapping);
    RUN_TEST(test_relay_level_mapping);
    RUN_TEST(test_fan_level_validation);

    // Cloud tests
    RUN_TEST(test_extract_id_token);
    RUN_TEST(test_extract_expires_in);
    RUN_TEST(test_missing_key);
    RUN_TEST(test_invalid_json);
    RUN_TEST(test_output_buffer_too_small);
    RUN_TEST(test_empty_value);

    return UNITY_END();
}
