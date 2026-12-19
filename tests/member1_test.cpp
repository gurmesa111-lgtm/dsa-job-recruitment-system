// This is member 1 (Kedir Lemecha )'s Test code 
#include "../include/applicant_registry.h"
#include "../include/benchmark.h"
#include "../include/hash_table.h"
#include "../include/models.h"

#include <cctype>
#include <cstring>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

static string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() &&
           isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start &&
           isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

static bool isValidEmail(const string& email) {
    if (email.empty()) return false;
    for (unsigned char ch : email) {
        if (isspace(ch)) return false;
    }
    size_t atPos = email.find('@');
    if (atPos == string::npos || atPos == 0) return false;
    if (email.find('@', atPos + 1) != string::npos) return false;

    size_t dotPos = email.find('.', atPos + 2);
    if (dotPos == string::npos || dotPos + 1 >= email.size()) return false;
    return true;
}

static bool isValidPhone(const string& phone) {
    if (phone.size() < 9 || phone.size() > 15) return false;
    size_t i = (phone[0] == '+') ? 1 : 0;
    if (i >= phone.size()) return false;
    for (; i < phone.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(phone[i]))) {
            return false;
        }
    }
    return true;
}

static bool isValidDate(const string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(static_cast<unsigned char>(date[i]))) return false;
    }
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    return (month >= 1 && month <= 12) && (day >= 1 && day <= 31);
}

static void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static Applicant makeApplicant(int id, const char* name, const char* email,
                               const char* phone, const char* edu, double gpa,
                               int exp, const char* skill, const char* date) {
    Applicant a{};
    a.applicantID = id;
    strncpy(a.fullName, name ? name : "", sizeof(a.fullName) - 1);
    strncpy(a.email, email ? email : "", sizeof(a.email) - 1);
    strncpy(a.phone, phone ? phone : "0911000000", sizeof(a.phone) - 1);
    strncpy(a.educationLevel, edu ? edu : "BSc",
            sizeof(a.educationLevel) - 1);
    a.gpa = gpa;
    a.yearsExperience = exp;
    strncpy(a.skills[0], skill ? skill : "", sizeof(a.skills[0]) - 1);
    a.skillCount = (skill && skill[0] != '\0') ? 1 : 0;
    a.qualificationScore = 0.0;
    strncpy(a.registeredDate, date ? date : "2026-12-18",
            sizeof(a.registeredDate) - 1);
    a.isActive = true;
    return a;
}

static void seedSampleApplicants(ApplicantRegistry& reg) {
    for (int i = 0; i < 15; ++i) {
        string name = "Applicant_" + to_string(i + 1);
        string email = "applicant" + to_string(i + 1) + "@example.com";
        Applicant a = makeApplicant(1001 + i, name.c_str(), email.c_str(),
                                    "0911000000", "BSc",
                                    2.5 + (i % 15) * 0.1, i % 6, "C++",
                                    "2026-12-18");
        reg.registerApplicant(a);
    }
}

static bool promptValidatedApplicant(int fixedID, Applicant& out) {
    int id = fixedID;
    double gpa = 0.0;
    int exp = 0;
    string name, email, phone, edu, skill, date;

    if (fixedID <= 0) {
        cout << "Applicant ID (positive integer): ";
        if (!(cin >> id)) {
            clearBadInput();
            cout << "[INVALID] Applicant ID must be a whole number.\n";
            return false;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } else {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Full Name: ";
    getline(cin, name);
    name = trim(name);

    cout << "Email (e.g. name@example.com): ";
    getline(cin, email);
    email = trim(email);

    cout << "Phone (e.g. 0911000000): ";
    getline(cin, phone);
    phone = trim(phone);

    cout << "Education Level (e.g. BSc, MSc): ";
    getline(cin, edu);
    edu = trim(edu);

    cout << "GPA (0.0 to 4.0): ";
    if (!(cin >> gpa)) {
        clearBadInput();
        cout << "[INVALID] GPA must be a decimal number.\n";
        return false;
    }

    cout << "Years of Experience (0 or more): ";
    if (!(cin >> exp)) {
        clearBadInput();
        cout << "[INVALID] Years of experience must be a whole number.\n";
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Primary Skill (e.g. C++): ";
    getline(cin, skill);
    skill = trim(skill);

    cout << "Registered Date (YYYY-MM-DD): ";
    getline(cin, date);
    date = trim(date);

    bool valid = true;
    if (id <= 0) {
        cout << "[INVALID] ID must be greater than 0.\n";
        valid = false;
    }
    if (name.size() < 2) {
        cout << "[INVALID] Full name must be at least 2 characters.\n";
        valid = false;
    }
    if (!isValidEmail(email)) {
        cout << "[INVALID] Email format is invalid (entered: \"" << email
             << "\"). Expected format like user@example.com.\n";
        valid = false;
    }
    if (!isValidPhone(phone)) {
        cout << "[INVALID] Phone must contain 9 to 15 digits.\n";
        valid = false;
    }
    if (edu.empty()) {
        cout << "[INVALID] Education level cannot be empty.\n";
        valid = false;
    }
    if (gpa < 0.0 || gpa > 4.0) {
        cout << "[INVALID] GPA must be between 0.0 and 4.0.\n";
        valid = false;
    }
    if (exp < 0) {
        cout << "[INVALID] Years of experience cannot be negative.\n";
        valid = false;
    }
    if (skill.empty()) {
        cout << "[INVALID] Skill cannot be empty.\n";
        valid = false;
    }
    if (!isValidDate(date)) {
        cout << "[INVALID] Date must use YYYY-MM-DD format.\n";
        valid = false;
    }

    if (!valid) {
        cout << "Result: Applicant data is NOT valid.\n";
        return false;
    }

    cout << "[VALID] All input fields passed validation.\n";
    out = makeApplicant(id, name.c_str(), email.c_str(), phone.c_str(),
                        edu.c_str(), gpa, exp, skill.c_str(), date.c_str());
    return true;
}


static void runSelfTests(ApplicantRegistry& reg) {
    bool ok = true;
    ok = ok && (reg.findByID(1001) != nullptr);
    ok = ok && (reg.findByID(9999) == nullptr);
    ok = ok && !reg.registerApplicant(
                   makeApplicant(1001, "Dup ID", "unique@example.com",
                                 "0911000000", "BSc", 3.5, 2, "SQL",
                                 "2026-12-18"));
    ok = ok && !reg.registerApplicant(
                   makeApplicant(2000, "Dup Email", "APPLICANT1@example.com",
                                 "0911000000", "BSc", 3.5, 2, "SQL",
                                 "2026-12-18"));
    ok = ok && !reg.registerApplicant(
                   makeApplicant(2001, "High GPA", "high@example.com",
                                 "0911000000", "BSc", 4.5, 1, "C++",
                                 "2026-12-18"));

    ApplicantHashTable ht(101, HASH_DIVISION);
    Applicant c1 = makeApplicant(101, "C1", "c1@x.com", "0911000000", "BSc",
                                 3.2, 1, "C++", "2026-12-18");
    Applicant c2 = makeApplicant(202, "C2", "c2@x.com", "0911000000", "BSc",
                                 3.4, 2, "C++", "2026-12-18");
    Applicant c3 = makeApplicant(303, "C3", "c3@x.com", "0911000000", "BSc",
                                 3.6, 3, "C++", "2026-12-18");
    ok = ok && ht.insertChaining(101, &c1) && ht.insertChaining(202, &c2) &&
         ht.insertChaining(303, &c3);
    ok = ok && ht.insertLinearProbing(101, &c1) &&
         ht.insertLinearProbing(202, &c2) && ht.insertLinearProbing(303, &c3);
    ok = ok && ht.removeChaining(202) && ht.searchChaining(202) == nullptr &&
         ht.searchChaining(303) == &c3;
    ok = ok && ht.removeLinearProbing(202) &&
         ht.searchLinearProbing(202) == nullptr &&
         ht.searchLinearProbing(303) == &c3;
    ht.displayHashStats();

    cout << (ok ? "[PASS] Member 1 checks passed.\n"
                : "[FAIL] One or more Member 1 checks failed.\n");
}

int main() {
    ApplicantRegistry reg(101, HASH_DIVISION);
    seedSampleApplicants(reg);

    int choice = -1;
    do {
        cout << "\n Applicant Registry Menu (Total: " << reg.getCount()
             << ") \n"
             << " Insert \n"
             << "1. Register applicant at end (registerApplicant)\n"
             << "2. Insert applicant at beginning (insertAtBeginning)\n"
             << "3. Insert applicant after position (insertAfterPosition)\n"
             << "\n Update & Delete \n"
             << "4. Update applicant by ID (updateApplicant)\n"
             << "5. Delete first applicant (deleteFirst)\n"
             << "6. Delete last applicant (deleteLast)\n"
             << "7. Delete applicant by ID (deleteApplicant)\n"
             << "\n Lookup & Export \n"
             << "8. Find applicant by ID (findByID)\n"
             << "9. Check if email exists (emailExists)\n"
             << "10. Export to array & benchmark (exportToArray)\n"
             << " \n Display & Tests \n"
             << "11. Display all forward (displayAllForward)\n"
             << "12. Display all backward (displayAllBackward)\n"
             << "13. Display hash index stats (displayIndexStats)\n"
             << "14. Run hash & registry self-tests\n"
             << "0. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice)) {
            clearBadInput();
            choice = -1;
            cout << "[INVALID] Please enter a menu number (0-14).\n";
            continue;
                    }

        switch (choice) {
            case 1: {
                Applicant a{};
                if (!promptValidatedApplicant(-1, a)) break;
                if (reg.registerApplicant(a)) {
                    cout << "[INSERTED] Registered #" << a.applicantID
                         << " at the end.\n";
                } else {
                    cout << "[REJECTED] Duplicate ID/email or invalid data.\n";
                }
                break;
            }

            case 2: {
                Applicant a{};
                if (!promptValidatedApplicant(-1, a)) break;
                if (reg.insertAtBeginning(a)) {
                    cout << "[INSERTED] Inserted #" << a.applicantID
                         << " at the beginning.\n";
                } else {
                    cout << "[REJECTED] Duplicate ID/email or invalid data.\n";
                }
                break;
            }

            case 3: {
                int pos = 0;
                cout << "Insert after position: ";
                if (!(cin >> pos)) {
                    clearBadInput();
                    cout << "[INVALID] Position must be a whole number.\n";
                    break;
                }
                Applicant a{};
                if (!promptValidatedApplicant(-1, a)) break;
                if (reg.insertAfterPosition(pos, a)) {
                    cout << "[INSERTED] Inserted #" << a.applicantID
                         << " after position " << pos << ".\n";
                } else {
                    cout << "[REJECTED] Invalid position or duplicate "
                            "ID/email.\n";
                }
                break;
            }

            case 4: {
                int id = 0;
                cout << "Enter Applicant ID to update: ";
                if (!(cin >> id)) {
                    clearBadInput();
                    cout << "[INVALID] ID must be a whole number.\n";
                    break;
                }
                if (reg.findByID(id) == nullptr) {
                    cout << "[NOT FOUND] No applicant with ID " << id << ".\n";
                    break;
                }
                cout << "Enter updated details for ID #" << id << ":\n";
                Applicant updated{};
                if (!promptValidatedApplicant(id, updated)) break;
                if (reg.updateApplicant(id, updated)) {
                    cout << "[UPDATED] Applicant #" << id << " updated.\n";
                } else {
                    cout << "[REJECTED] Update failed (email may already "
                            "belong to another applicant).\n";
                }
                break;
            }

            case 5:
                if (reg.deleteFirst()) {
                    cout << "[DELETED] Removed the first applicant.\n";
                } else {
                    cout << "[EMPTY] No applicants to delete.\n";
                }
                break;

            case 6:
                if (reg.deleteLast()) {
                    cout << "[DELETED] Removed the last applicant.\n";
                } else {
                    cout << "[EMPTY] No applicants to delete.\n";
                }
                break;

            case 7: {
                int id = 0;
                cout << "Enter Applicant ID to delete: ";
                if (!(cin >> id)) {
                    clearBadInput();
                    cout << "[INVALID] ID must be a whole number.\n";
                    break;
                }
                if (reg.deleteApplicant(id)) {
                    cout << "[DELETED] Removed applicant #" << id << ".\n";
                } else {
                    cout << "[NOT FOUND] Could not delete ID " << id << ".\n";
                }
                break;
            }

            case 8: {
                int id = 0;
                cout << "Enter Applicant ID to search: ";
                if (!(cin >> id)) {
                    clearBadInput();
                    cout << "[INVALID] ID must be a whole number.\n";
                    break;
                }
                Applicant* found = reg.findByID(id);
                if (found != nullptr) {
                    cout << "[FOUND] ID: " << found->applicantID
                         << " | Name: " << found->fullName
                         << " | Email: " << found->email
                         << " | GPA: " << found->gpa << "\n";
                } else {
                    cout << "[NOT FOUND] No applicant with ID " << id << ".\n";
                }
                break;
            }

            case 9: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                string email;
                cout << "Enter email to check: ";
                getline(cin, email);
                email = trim(email);
                if (reg.emailExists(email.c_str())) {
                    cout << "[EXISTS] \"" << email
                         << "\" is already registered.\n";
                } else {
                    cout << "[NOT FOUND] \"" << email
                         << "\" is not in the registry.\n";
                }
                break;
            }

            case 10: {
                int total = reg.getCount();
                int capacity = (total > 0) ? total : 1;
                Applicant** arr = new Applicant*[capacity]{};
                Benchmark bm;
                bm.startTimer();
                int exported = reg.exportToArray(arr, total);
                double ms = bm.stopTimerMs();
                delete[] arr;
                BenchmarkResult row = {"exportToArray", exported, exported, 0,
                                       ms, "O(n)"};
                Benchmark::printBenchmarkTable(&row, 1);
                break;
            }

            case 11:
                reg.displayAllForward();
                break;

            case 12:
                reg.displayAllBackward();
                break;

            case 13:
                reg.displayIndexStats();
                break;

            case 14:
                runSelfTests(reg);
                break;

            case 0:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "[INVALID] Choose an option between 0 and 14.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
