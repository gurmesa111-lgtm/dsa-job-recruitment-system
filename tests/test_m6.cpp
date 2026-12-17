#include <cassert>
#include <cstring>
#include <iostream>
#include "expression_eval.h"
#include "stack_undo_redo.h"
#include "status_manager.h"

static Application makeApp(int appId, int applicantId, int vacId) {
    Application a{};
    a.applicationID = appId;
    a.applicantID = applicantId;
    a.vacancyID = vacId;
    a.status = STATUS_SUBMITTED;
    a.matchScore = 80.0;
    return a;
}

int main() {
    StatusManager sm;
    assert(sm.addApplicationRecord(makeApp(3001, 1001, 2001)));
    assert(sm.addApplicationRecord(makeApp(3002, 1002, 2001)));
    assert(sm.addApplicationRecord(makeApp(3003, 1003, 2002)));
    assert(!sm.addApplicationRecord(makeApp(3004, 1001, 2001))); // duplicate (applicant, vacancy)
    assert(sm.getApplicationCount() == 3);

    // Undo twice -> SUBMITTED, Redo once -> SCREENING
    assert(sm.updateStatus(3001, STATUS_SCREENING, "Passed CV filter"));
    assert(sm.updateStatus(3001, STATUS_SHORTLISTED, "Strong DSA"));
    assert(sm.undoLastStatusChange());
    assert(sm.findApplicationByID(3001)->status == STATUS_SCREENING);
    assert(sm.undoLastStatusChange());
    assert(sm.findApplicationByID(3001)->status == STATUS_SUBMITTED);
    assert(sm.redoLastStatusChange());
    assert(sm.findApplicationByID(3001)->status == STATUS_SCREENING);

    // New update clears Redo stack; cannot change REJECTED directly
    assert(sm.undoLastStatusChange());
    assert(sm.getRedoCount() == 2);
    assert(sm.updateStatus(3001, STATUS_REJECTED, "Withdrew"));
    assert(sm.getRedoCount() == 0);
    assert(!sm.redoLastStatusChange());
    assert(!sm.updateStatus(3001, STATUS_HIRED, "Should fail"));

    // Brackets, Infix-to-Postfix & Formula evaluation (= 155)
    ExpressionEvaluator eval;
    assert(eval.areBracketsBalanced("((gpa * 25) + (exp * 10))") == true);
    assert(eval.areBracketsBalanced("(gpa * 25))") == false);

    char postfix[256];
    assert(eval.infixToPostfix("(gpa * 25) + (exp * 10) + (skills * 5)", postfix));
    assert(std::strcmp(postfix, "gpa 25 * exp 10 * + skills 5 * +") == 0);

    double score = eval.evaluateInfixFormula("(gpa * 25) + (exp * 10) + (skills * 5)", 3.6, 4, 5);
    assert(score > 154.99 && score < 155.01);

    // ArrayStack underflow and overflow
    CharStack cs;
    char ch = '\0';
    assert(!cs.pop(ch));
    for (int i = 0; i < MAX_STACK; i++) {
        assert(cs.push('a'));
    }
    assert(cs.isFull());
    assert(!cs.push('b'));

    sm.displayApplicationsByStatus(STATUS_SUBMITTED);
    sm.displayAuditLogBackward();
    std::cout << "\nAll Member 6 tests PASSED!\n";
    return 0;
}
