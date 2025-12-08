#include <UnitTest++/UnitTest++.h>
#include "code.h"
#include <string>

std::string s = "HELLO";

SUITE(KeyTest) {
    TEST(ValidKey) {
        code cipher(3, "HELLO");
        CHECK_EQUAL("LXEOHL", cipher.encryption(s));
    }
    
    TEST(LongKey) {
        CHECK_THROW(code(1, "HELLO"), cipher_error);
    }
}

struct KeyB_fixture {
    code* t;
    KeyB_fixture() {
        t = new code(3, "HELLO");
    }
    ~KeyB_fixture() {
        delete t;
    }
};

SUITE(EncryptTest) {
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        std::string input = "HELLO";
        CHECK_EQUAL("LXEOHL", t->encryption(input));
    }
    
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        std::string input = "hello";
        CHECK_EQUAL("LXEOHL", t->encryption(input));
    }
    
    TEST_FIXTURE(KeyB_fixture, StringWithWhitspaceAndPunct) {
        std::string input = "HELLO WORLD";
        CHECK_EQUAL("LXWXLXOROLHLDO", t->encryption(input));
    }
    
    TEST_FIXTURE(KeyB_fixture, StringWithNumbers) {
        std::string input = "HELL6";
        CHECK_THROW(t->encryption(input), cipher_error);
    }
    
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        std::string input = "";
        CHECK_THROW(t->encryption(input), cipher_error);
    }
    
    TEST_FIXTURE(KeyB_fixture, NoAlphaString) {
        std::string input = "1234+8765=9999?";
        CHECK_THROW(t->encryption(input), cipher_error);
    }
    
    TEST(MaxShiftKey) {
        code cipher(8, "ABCDEFGH");
        std::string input = "ABCDEFGH";
        CHECK_EQUAL("HGFEDCBA", cipher.encryption(input));
    }
}

SUITE(DecryptText) {
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        std::string ciphertext = "LXEOHL";
        std::string plaintext = "HELLO";
        CHECK_EQUAL("HELLO", t->transcript(ciphertext, plaintext));
    }
    
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        std::string ciphertext = "lxeohl";
        std::string plaintext = "hello";
        CHECK_EQUAL("hello", t->transcript(ciphertext, plaintext));
    }
    
    TEST_FIXTURE(KeyB_fixture, WhitespaceString) {
        std::string ciphertext = "LXWXLXOROLHLDO";
        std::string plaintext = "HELLO WORLD";
        CHECK_THROW(t->transcript(ciphertext, plaintext), cipher_error);
    }
    
    TEST_FIXTURE(KeyB_fixture, DigitsString) {
        std::string ciphertext = "HELL6";
        std::string plaintext = "HELL6";
        CHECK_THROW(t->transcript(ciphertext, plaintext), cipher_error);
    }
    
    TEST_FIXTURE(KeyB_fixture, PunctString) {
        std::string ciphertext = "HELLO!";
        std::string plaintext = "HELLO!";
        CHECK_THROW(t->transcript(ciphertext, plaintext), cipher_error);
    }
    
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        std::string ciphertext = "";
        std::string plaintext = "";
        CHECK_THROW(t->transcript(ciphertext, plaintext), cipher_error);
    }
    
    TEST(MaxShiftKey) {
        code cipher(8, "ABCDEFGH");
        std::string ciphertext = "HGFEDCBA";
        std::string plaintext = "ABCDEFGH";
        CHECK_EQUAL("ABCDEFGH", cipher.transcript(ciphertext, plaintext));
    }
}

int main(int argc, char** argv)
{
    return UnitTest::RunAllTests();
}
