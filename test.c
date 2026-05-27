#include <stdio.h>
#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "header.h"

// Nhóm 1: Test ngoại lệ (Invalid Inputs - Dựa trên biên)
void test_invalid_inputs(void) {
    CU_ASSERT_STRING_EQUAL(process_loan(17, 20.0f, 750, 'C'), "Invalid Input"); // TC_01
    CU_ASSERT_STRING_EQUAL(process_loan(66, 20.0f, 750, 'C'), "Invalid Input"); // TC_02
    CU_ASSERT_STRING_EQUAL(process_loan(30, 4.9f,  750, 'C'), "Invalid Input"); // TC_03
    CU_ASSERT_STRING_EQUAL(process_loan(30, 500.1f,750, 'C'), "Invalid Input"); // TC_04
    CU_ASSERT_STRING_EQUAL(process_loan(30, 20.0f, 299, 'C'), "Invalid Input"); // TC_05
    CU_ASSERT_STRING_EQUAL(process_loan(30, 20.0f, 851, 'C'), "Invalid Input"); // TC_06
    CU_ASSERT_STRING_EQUAL(process_loan(30, 20.0f, 750, 'X'), "Invalid Input"); // TC_07
}

// Nhóm 2: Test logic nghiệp vụ (Dựa trên Decision Table kết hợp Biên)
void test_business_logic(void) {
    CU_ASSERT_STRING_EQUAL(process_loan(30, 10.0f, 300, 'C'), "REJECT");        // TC_08
    CU_ASSERT_STRING_EQUAL(process_loan(30, 14.9f, 501, 'C'), "REJECT");        // TC_09
    CU_ASSERT_STRING_EQUAL(process_loan(30, 5.0f,  701, 'F'), "REJECT");        // TC_10
    CU_ASSERT_STRING_EQUAL(process_loan(30, 10.0f, 850, 'C'), "MANUAL REVIEW"); // TC_11
    CU_ASSERT_STRING_EQUAL(process_loan(30, 15.0f, 700, 'C'), "APPROVE");       // TC_12
    CU_ASSERT_STRING_EQUAL(process_loan(30, 500.0f,800, 'F'), "MANUAL REVIEW"); // TC_13
}

int main() {
    // Khởi tạo registry của CUnit
    if (CUE_SUCCESS != CU_initialize_registry())
        return CU_get_error();

    // Thêm test suite
    CU_pSuite pSuite = CU_add_suite("LoanApproval_TestSuite", NULL, NULL);
    if (NULL == pSuite) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    // Thêm các test cases vào suite
    if ((NULL == CU_add_test(pSuite, "Test Invalid Inputs (BVA & EP)", test_invalid_inputs)) ||
        (NULL == CU_add_test(pSuite, "Test Business Logic (Decision Table)", test_business_logic))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    // Chạy toàn bộ test hiển thị chi tiết
    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    
    // Dọn dẹp bộ nhớ và thoát
    CU_cleanup_registry();
    return CU_get_error();
}
