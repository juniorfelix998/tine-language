#include "test_framework.h"
#include "tine/vm.h"


extern void run_test_lexer_creates(void);
extern void run_test_lexer_returns_eof(void);
extern void run_test_parser_stub(void);
extern void run_test_semantic_stub(void);
extern void run_test_interpreter_stub(void);


TEST(vm_stub) {
    ASSERT(true);
}

int main(void) {
    printf("Tine Test Suite\n");
    printf("========================================\n");

    // Lexer tests
    RUN_TEST(lexer_creates);
    RUN_TEST(lexer_returns_eof);

    // Other component stubs
    RUN_TEST(parser_stub);
    RUN_TEST(semantic_stub);
    RUN_TEST(interpreter_stub);
    RUN_TEST(vm_stub);

    TEST_SUMMARY();
}
