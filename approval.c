#include "header.h"

const char* process_loan(int age, float income, int credit_score, char employment) {
    // 1. Kiểm tra ràng buộc dữ liệu (Invalid Input)
    if (age < 18 || age > 65) return "Invalid Input";
    if (income < 5.0f || income > 500.0f) return "Invalid Input";
    if (credit_score < 300 || credit_score > 850) return "Invalid Input";
    if (employment != 'C' && employment != 'F') return "Invalid Input";

    // 2. Phân loại rủi ro (1: High, 2: Medium, 3: Low)
    int risk = 0; 
    if (credit_score >= 300 && credit_score <= 500) risk = 1;
    else if (credit_score >= 501 && credit_score <= 700) risk = 2;
    else if (credit_score >= 701 && credit_score <= 850) risk = 3;

    // 3. Xử lý Logic nghiệp vụ theo bảng quyết định
    if (risk == 1) {
        return "REJECT"; 
    }

    if (income < 15.0f) {
        if (employment == 'F' || risk == 2) return "REJECT"; 
        if (employment == 'C' && risk == 3) return "MANUAL REVIEW"; 
    } else {
        if (risk == 2 || risk == 3) {
            if (employment == 'C') return "APPROVE"; 
            if (employment == 'F') return "MANUAL REVIEW"; 
        }
    }
    
    return "Invalid Input"; // Fallback an toàn
}

