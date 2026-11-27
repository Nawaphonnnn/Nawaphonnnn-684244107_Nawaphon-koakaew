/*
 ============================================================
  LAB 1 : PROPOSITIONAL LOGIC TESTING
 ------------------------------------------------------------
  โปรแกรมแสดงตารางค่าความจริง (Truth Table) ของตัวดำเนินการ
  ตรรกะศาสตร์ทั้ง 8 ตัว เขียนให้เหมาะกับนักศึกษาพื้นฐาน C++
 ============================================================
*/
#include <iostream>
#include <string>
using namespace std;

// ============================================================
// ฟังก์ชันช่วยเหลือ (Utility Functions)
// ============================================================

// เปลี่ยนค่าจริง/เท็จเป็นตัวอักษร T หรือ F
char TF(bool value) {
    return value ? 'T' : 'F';
}

// พิมพ์ผลลัพธ์ให้อยู่กึ่งกลางของคอลัมน์ที่มีความกว้าง width
void printCell(bool value, int width) {
    int left = (width - 1) / 2;
    int right = width - 1 - left;
    cout << string(left, ' ') << TF(value) << string(right, ' ');
}

// พิมพ์หัวข้อก่อนแสดงตารางแต่ละตาราง
void printTitle(const string& title) {
    cout << "\n========================================" << endl;
    cout << "  " << title << endl;
    cout << "========================================" << endl;
}

// พิมพ์เส้นบนสุดและหัวตารางของตารางที่มีตัวแปร 2 ตัว (p, q)
void printBinaryHeader(const string& expr) {
    int w = static_cast<int>(expr.length());
    cout << "+---+---+" << string(w + 2, '-') << "+" << endl;
    cout << "| p | q | " << expr << " |" << endl;
    cout << "+===+===+" << string(w + 2, '=') << "+" << endl;
}

// พิมพ์ 1 แถวข้อมูลของตารางที่มีตัวแปร 2 ตัว
void printBinaryRow(bool p, bool q, bool result, int width) {
    cout << "| " << TF(p) << " | " << TF(q) << " | ";
    printCell(result, width);
    cout << " |" << endl;
}

// พิมพ์เส้นล่างสุดของตารางที่มีตัวแปร 2 ตัว
void printBinaryFooter(const string& expr) {
    int w = static_cast<int>(expr.length());
    cout << "+---+---+" << string(w + 2, '-') << "+" << endl;
}

// ============================================================
// ฟังก์ชันแสดงตารางค่าความจริง (Truth Table Functions)
// ============================================================

// 1) NOT : !p
void testNOT() {
    string expr = "!p";
    int w = static_cast<int>(expr.length());

    printTitle("NOT  (!p)");
    cout << "+---+" << string(w + 2, '-') << "+" << endl;
    cout << "| p | " << expr << " |" << endl;
    cout << "+===+" << string(w + 2, '=') << "+" << endl;

    for (int i = 0; i < 2; i++) {
        bool p = (i == 0);              // i=0 คือ T, i=1 คือ F
        cout << "| " << TF(p) << " | ";
        printCell(!p, w);
        cout << " |" << endl;
    }
    cout << "+---+" << string(w + 2, '-') << "+" << endl;
}

// 2) AND : p && q
void testAND() {
    string expr = "p && q";
    int w = static_cast<int>(expr.length());
    bool values[2] = {true, false};     // ลำดับแถวมาตรฐาน T, F

    printTitle("AND  (p && q)");
    printBinaryHeader(expr);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            bool p = values[i];
            bool q = values[j];
            printBinaryRow(p, q, p && q, w);
        }
    }
    printBinaryFooter(expr);
}

// 3) OR : p || q
void testOR() {
    string expr = "p || q";
    int w = static_cast<int>(expr.length());
    bool values[2] = {true, false};

    printTitle("OR  (p || q)");
    printBinaryHeader(expr);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            bool p = values[i];
            bool q = values[j];
            printBinaryRow(p, q, p || q, w);
        }
    }
    printBinaryFooter(expr);
}

// 4) XOR : p != q  (จริงเมื่อค่า p กับ q ต่างกัน)
void testXOR() {
    string expr = "p XOR q";
    int w = static_cast<int>(expr.length());
    bool values[2] = {true, false};

    printTitle("XOR  (p != q)");
    printBinaryHeader(expr);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            bool p = values[i];
            bool q = values[j];
            printBinaryRow(p, q, p != q, w);
        }
    }
    printBinaryFooter(expr);
}

// 5) IMPLICATION : p -> q  หรือ  !p || q
void testIMPLICATION() {
    string expr = "p -> q";
    int w = static_cast<int>(expr.length());
    bool values[2] = {true, false};

    printTitle("IMPLICATION  (p -> q)");
    printBinaryHeader(expr);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            bool p = values[i];
            bool q = values[j];
            printBinaryRow(p, q, !p || q, w);
        }
    }
    printBinaryFooter(expr);
}

// 6) BICONDITIONAL : p <-> q  หรือ  p == q
void testBICONDITIONAL() {
    string expr = "p <-> q";
    int w = static_cast<int>(expr.length());
    bool values[2] = {true, false};

    printTitle("BICONDITIONAL  (p <-> q)");
    printBinaryHeader(expr);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            bool p = values[i];
            bool q = values[j];
            printBinaryRow(p, q, p == q, w);
        }
    }
    printBinaryFooter(expr);
}

// 7) NAND : !(p && q)
void testNAND() {
    string expr = "!(p && q)";
    int w = static_cast<int>(expr.length());
    bool values[2] = {true, false};

    printTitle("NAND  (!(p && q))");
    printBinaryHeader(expr);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            bool p = values[i];
            bool q = values[j];
            printBinaryRow(p, q, !(p && q), w);
        }
    }
    printBinaryFooter(expr);
}

// 8) NOR : !(p || q)
void testNOR() {
    string expr = "!(p || q)";
    int w = static_cast<int>(expr.length());
    bool values[2] = {true, false};

    printTitle("NOR  (!(p || q))");
    printBinaryHeader(expr);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            bool p = values[i];
            bool q = values[j];
            printBinaryRow(p, q, !(p || q), w);
        }
    }
    printBinaryFooter(expr);
}

// แสดงตารางทั้ง 8 ตารางต่อเนื่องกัน
void showAllTables() {
    testNOT();
    testAND();
    testOR();
    testXOR();
    testIMPLICATION();
    testBICONDITIONAL();
    testNAND();
    testNOR();
}

// ============================================================
// เมนูและฟังก์ชันหลัก
// ============================================================

// แสดงเมนูให้ผู้ใช้เลือก
void showMenu() {
    cout << "\n========================================" << endl;
    cout << "   LAB 1 : PROPOSITIONAL LOGIC TESTING" << endl;
    cout << "========================================" << endl;
    cout << "   1. NOT" << endl;
    cout << "   2. AND" << endl;
    cout << "   3. OR" << endl;
    cout << "   4. XOR" << endl;
    cout << "   5. IMPLICATION" << endl;
    cout << "   6. BICONDITIONAL" << endl;
    cout << "   7. NAND" << endl;
    cout << "   8. NOR" << endl;
    cout << "   9. แสดงตารางทั้งหมด (Show All)" << endl;
    cout << "   0. ออกจากโปรแกรม (Exit)" << endl;
    cout << "========================================" << endl;
    cout << "เลือกเมนู (Enter your choice): ";
}

int main() {
    int choice;

    while (true) {
        showMenu();

        // กันกรณีผู้ใช้พิมพ์ตัวอักษรแทนตัวเลข
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\n[!] กรุณาใส่เป็นตัวเลขเท่านั้น" << endl;
            continue;
        }

        cout << endl;
        switch (choice) {
            case 1: testNOT();           break;
            case 2: testAND();           break;
            case 3: testOR();            break;
            case 4: testXOR();           break;
            case 5: testIMPLICATION();   break;
            case 6: testBICONDITIONAL(); break;
            case 7: testNAND();          break;
            case 8: testNOR();           break;
            case 9: showAllTables();     break;
            case 0:
                cout << "========================================" << endl;
                cout << "  ขอบคุณที่ใช้โปรแกรม! (Goodbye)" << endl;
                cout << "========================================" << endl;
                return 0;
            default:
                cout << "[!] เมนูไม่ถูกต้อง กรุณาเลือก 0 - 9" << endl;
                break;
        }
    }

    return 0;
}
