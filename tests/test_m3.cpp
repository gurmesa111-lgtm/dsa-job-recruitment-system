#include <cassert>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include "application_queue.h"
#include "circular_recruiter.h"
#include "priority_scheduler.h"

using namespace std;

static Application makeApp(int appID, int applicantID, int vacancyID, int tier = 3, double score = 70.0) {
    Application app{};
    app.applicationID = appID;
    app.applicantID = applicantID;
    app.vacancyID = vacancyID;
    app.status = STATUS_SUBMITTED;
    app.matchScore = score;
    app.priorityTier = tier;
    app.assignedRecruiterID = -1;
    return app;
}

static void testCircularIntakeQueue() {
    CircularIntakeQueue queue;
    Application out{};

    assert(queue.isEmpty());
    assert(!queue.isFull());
    assert(queue.getSize() == 0);
    assert(!queue.dequeue(out));
    assert(!queue.peek(out));

    // Fill to capacity (100) and verify full condition.
    for (int i = 0; i < 100; i++) {
        assert(queue.enqueue(makeApp(3000 + i, 1000 + i, 2001)));
    }
    assert(queue.isFull());
    assert(queue.getSize() == 100);
    assert(!queue.enqueue(makeApp(3999, 1999, 2001)));

    // Dequeue 40 items to move front forward and verify FIFO.
    for (int i = 0; i < 40; i++) {
        assert(queue.dequeue(out));
        assert(out.applicationID == 3000 + i);
    }
    assert(queue.getSize() == 60);

    // Enqueue 40 more items to force circular wrap-around.
    for (int i = 100; i < 140; i++) {
        assert(queue.enqueue(makeApp(3000 + i, 1000 + i, 2002)));
    }
    assert(queue.isFull());
    assert(queue.getSize() == 100);

    assert(queue.peek(out));
    assert(out.applicationID == 3040);

    // Drain all 100 items and verify FIFO ordering across wrap-around.
    for (int i = 40; i < 140; i++) {
        assert(queue.dequeue(out));
        assert(out.applicationID == 3000 + i);
    }
    assert(queue.isEmpty());
    assert(queue.getSize() == 0);

    // Reuse after reset to empty.
    assert(queue.enqueue(makeApp(4001, 1001, 2001)));
    assert(queue.enqueue(makeApp(4002, 1002, 2001)));
    assert(queue.dequeue(out) && out.applicationID == 4001);
    assert(queue.dequeue(out) && out.applicationID == 4002);
    assert(queue.isEmpty());

    cout << "[PASS] CircularIntakeQueue\n";
}

static void testUrgentReviewDeque() {
    UrgentReviewDeque dq;
    Application out{};

    assert(dq.isEmpty());
    assert(dq.getSize() == 0);
    assert(!dq.dequeueFront(out));
    assert(!dq.dequeueRear(out));
    assert(!dq.peekFront(out));
    assert(!dq.peekRear(out));

    // One-node case via front and rear.
    assert(dq.enqueueFront(makeApp(1, 10, 20, 1, 95.0)));
    assert(dq.getSize() == 1);
    assert(dq.peekFront(out) && out.applicationID == 1);
    assert(dq.peekRear(out) && out.applicationID == 1);
    assert(dq.dequeueRear(out) && out.applicationID == 1);
    assert(dq.isEmpty());

    assert(dq.enqueueRear(makeApp(2, 11, 20, 1, 90.0)));
    assert(dq.dequeueFront(out) && out.applicationID == 2);
    assert(dq.isEmpty());

    // Multi-node mixed front/rear operations: final order [30, 10, 20, 40].
    assert(dq.enqueueRear(makeApp(10, 100, 200, 1, 80.0)));
    assert(dq.enqueueRear(makeApp(20, 101, 200, 1, 85.0)));
    assert(dq.enqueueFront(makeApp(30, 102, 200, 1, 99.0)));
    assert(dq.enqueueRear(makeApp(40, 103, 200, 1, 75.0)));
    assert(dq.getSize() == 4);

    assert(dq.peekFront(out) && out.applicationID == 30);
    assert(dq.peekRear(out) && out.applicationID == 40);

    assert(dq.dequeueFront(out) && out.applicationID == 30);
    assert(dq.dequeueRear(out) && out.applicationID == 40);
    assert(dq.dequeueFront(out) && out.applicationID == 10);
    assert(dq.dequeueRear(out) && out.applicationID == 20);
    assert(dq.isEmpty());
    assert(dq.getSize() == 0);

    cout << "[PASS] UrgentReviewDeque\n";
}

static void testInterviewWaitingQueue() {
    InterviewWaitingQueue wq;
    Application out{};

    assert(wq.isEmpty());
    assert(wq.getSize() == 0);
    assert(!wq.dequeue(out));
    assert(!wq.peek(out));

    // One-node case.
    assert(wq.enqueue(makeApp(501, 10, 20)));
    assert(wq.getSize() == 1);
    assert(wq.peek(out) && out.applicationID == 501);
    assert(wq.dequeue(out) && out.applicationID == 501);
    assert(wq.isEmpty());

    // Multi-node FIFO order.
    assert(wq.enqueue(makeApp(502, 11, 20)));
    assert(wq.enqueue(makeApp(503, 12, 20)));
    assert(wq.enqueue(makeApp(504, 13, 20)));
    assert(wq.getSize() == 3);

    assert(wq.peek(out) && out.applicationID == 502);
    assert(wq.dequeue(out) && out.applicationID == 502);
    assert(wq.dequeue(out) && out.applicationID == 503);
    assert(wq.dequeue(out) && out.applicationID == 504);
    assert(wq.isEmpty());
    assert(!wq.dequeue(out));

    cout << "[PASS] InterviewWaitingQueue\n";
}

static void testInterviewPriorityQueue() {
    InterviewPriorityQueue pq;
    Application out{};

    assert(pq.isEmpty());
    assert(pq.getSize() == 0);
    assert(!pq.dequeueHighestPriority(out));
    assert(!pq.peek(out));

    // Insert mixed tiers, scores, and exact ties to verify all priority rules.
    assert(pq.enqueue(makeApp(101, 1, 2001, 3, 95.0))); // Tier 3, 95
    assert(pq.enqueue(makeApp(102, 2, 2001, 1, 80.0))); // Tier 1, 80 (first tie)
    assert(pq.enqueue(makeApp(103, 3, 2001, 2, 88.0))); // Tier 2, 88
    assert(pq.enqueue(makeApp(104, 4, 2001, 1, 92.0))); // Tier 1, 92
    assert(pq.enqueue(makeApp(105, 5, 2001, 1, 80.0))); // Tier 1, 80 (second tie -> after 102)
    assert(pq.enqueue(makeApp(106, 6, 2001, 2, 91.5))); // Tier 2, 91.5
    assert(pq.enqueue(makeApp(107, 7, 2001, 3, 95.0))); // Tier 3, 95 (second tie -> after 101)
    assert(pq.enqueue(makeApp(108, 8, 2001, 2, 88.0))); // Tier 2, 88 (second tie -> after 103)

    assert(pq.getSize() == 8);
    assert(pq.peek(out) && out.applicationID == 104);

    int expectedOrder[] = {104, 102, 105, 106, 103, 108, 101, 107};
    for (int i = 0; i < 8; i++) {
        assert(pq.dequeueHighestPriority(out));
        assert(out.applicationID == expectedOrder[i]);
    }
    assert(pq.isEmpty());
    assert(!pq.dequeueHighestPriority(out));

    // Confirm tail pointer stays valid when re-inserting after empty.
    assert(pq.enqueue(makeApp(201, 1, 2001, 2, 70.0)));
    assert(pq.enqueue(makeApp(202, 2, 2001, 2, 60.0)));
    assert(pq.dequeueHighestPriority(out) && out.applicationID == 201);
    assert(pq.dequeueHighestPriority(out) && out.applicationID == 202);
    assert(pq.isEmpty());

    cout << "[PASS] InterviewPriorityQueue\n";
}

static void testDemergeAndMerge() {
    InterviewPriorityQueue mixed;
    InterviewPriorityQueue urgentQ;
    InterviewPriorityQueue standardQ;
    Application out{};

    mixed.enqueue(makeApp(301, 1, 2001, 2, 85.0));
    mixed.enqueue(makeApp(302, 2, 2001, 1, 78.0));
    mixed.enqueue(makeApp(303, 3, 2001, 3, 99.0));
    mixed.enqueue(makeApp(304, 4, 2001, 1, 95.0));
    mixed.enqueue(makeApp(305, 5, 2001, 1, 78.0)); // tie with 302
    mixed.enqueue(makeApp(306, 6, 2001, 2, 90.0));

    mixed.demergeByTier(urgentQ, standardQ);

    assert(mixed.isEmpty());
    assert(urgentQ.getSize() == 3);
    assert(standardQ.getSize() == 3);

    // Re-merge urgentQ (highQ) first, then standardQ (lowQ).
    InterviewPriorityQueue merged;
    merged.mergeQueues(urgentQ, standardQ);

    assert(urgentQ.isEmpty());
    assert(standardQ.isEmpty());
    assert(merged.getSize() == 6);

    int expectedMerged[] = {304, 302, 305, 306, 301, 303};
    for (int i = 0; i < 6; i++) {
        assert(merged.dequeueHighestPriority(out));
        assert(out.applicationID == expectedMerged[i]);
    }
    assert(merged.isEmpty());

    // Explicitly verify highQ-first behavior even when lowQ holds a Tier 1 item.
    InterviewPriorityQueue highQ;
    InterviewPriorityQueue lowQ;
    highQ.enqueue(makeApp(401, 1, 2002, 2, 70.0));
    highQ.enqueue(makeApp(402, 2, 2002, 3, 60.0));
    lowQ.enqueue(makeApp(403, 3, 2002, 1, 99.0));
    lowQ.enqueue(makeApp(404, 4, 2002, 2, 85.0));

    InterviewPriorityQueue highFirstMerged;
    highFirstMerged.mergeQueues(highQ, lowQ);
    assert(highQ.isEmpty());
    assert(lowQ.isEmpty());
    assert(highFirstMerged.getSize() == 4);

    int expectedHighFirst[] = {401, 402, 403, 404};
    for (int i = 0; i < 4; i++) {
        assert(highFirstMerged.dequeueHighestPriority(out));
        assert(out.applicationID == expectedHighFirst[i]);
    }
    assert(highFirstMerged.isEmpty());

    cout << "[PASS] DemergeAndMerge\n";
}

static Recruiter makeRecruiter(int id, const char* name, const char* dept) {
    Recruiter r{};
    r.recruiterID = id;
    std::strncpy(r.name, name, sizeof(r.name) - 1);
    std::strncpy(r.specialtyDept, dept, sizeof(r.specialtyDept) - 1);
    r.assignedCount = 0;
    return r;
}

static string captureDisplayForward(const CircularRecruiterRing& ring) {
    ostringstream buffer;
    streambuf* oldBuf = cout.rdbuf(buffer.rdbuf());
    ring.displayForward();
    cout.rdbuf(oldBuf);
    return buffer.str();
}

static string captureDisplayBackward(const CircularRecruiterRing& ring) {
    ostringstream buffer;
    streambuf* oldBuf = cout.rdbuf(buffer.rdbuf());
    ring.displayBackward();
    cout.rdbuf(oldBuf);
    return buffer.str();
}

static void testCircularRecruiterRing() {
    CircularRecruiterRing ring;

    assert(ring.isEmpty());
    assert(ring.getSize() == 0);
    assert(ring.assignNextRecruiter() == nullptr);
    assert(!ring.deleteRecruiter(999));

    assert(ring.insertEnd(makeRecruiter(1, "R1", "Engineering")));
    assert(ring.insertEnd(makeRecruiter(2, "R2", "Data")));
    assert(ring.insertEnd(makeRecruiter(3, "R3", "Product")));
    assert(!ring.insertEnd(makeRecruiter(2, "Duplicate", "Data")));
    assert(ring.getSize() == 3);

    // Verify forward (1 -> 2 -> 3) and backward (3 -> 2 -> 1) traversal.
    string fwd = captureDisplayForward(ring);
    size_t f1 = fwd.find("ID: 1");
    size_t f2 = fwd.find("ID: 2");
    size_t f3 = fwd.find("ID: 3");
    assert(f1 != string::npos && f2 != string::npos && f3 != string::npos);
    assert(f1 < f2 && f2 < f3);

    string bwd = captureDisplayBackward(ring);
    size_t b3 = bwd.find("ID: 3");
    size_t b2 = bwd.find("ID: 2");
    size_t b1 = bwd.find("ID: 1");
    assert(b3 != string::npos && b2 != string::npos && b1 != string::npos);
    assert(b3 < b2 && b2 < b1);

    // Assign 6 times: expect R1, R2, R3, R1, R2, R3.
    int expectedSeq[] = {1, 2, 3, 1, 2, 3};
    for (int i = 0; i < 6; i++) {
        Recruiter* assigned = ring.assignNextRecruiter();
        assert(assigned != nullptr);
        assert(assigned->recruiterID == expectedSeq[i]);
        assert(assigned->assignedCount == (i / 3) + 1);
    }

    // Cursor is now at R1. Delete head (R1) to verify cursor advances to R2.
    assert(ring.deleteRecruiter(1));
    assert(ring.getSize() == 2);
    Recruiter* next = ring.assignNextRecruiter();
    assert(next != nullptr && next->recruiterID == 2 && next->assignedCount == 3);

    // Re-insert R4 at tail, then delete middle (R3).
    assert(ring.insertEnd(makeRecruiter(4, "R4", "HR")));
    assert(ring.getSize() == 3);
    // Cursor is currently at R3; deleting it must advance cursor to R4.
    assert(ring.deleteRecruiter(3));
    assert(ring.getSize() == 2);
    next = ring.assignNextRecruiter();
    assert(next != nullptr && next->recruiterID == 4 && next->assignedCount == 1);

    // Delete tail (R4) and verify remaining single node (R2).
    assert(ring.deleteRecruiter(4));
    assert(ring.getSize() == 1);
    assert(!ring.deleteRecruiter(4));
    next = ring.assignNextRecruiter();
    assert(next != nullptr && next->recruiterID == 2);

    // Delete only remaining node (R2).
    assert(ring.deleteRecruiter(2));
    assert(ring.isEmpty());
    assert(ring.getSize() == 0);
    assert(ring.assignNextRecruiter() == nullptr);

    cout << "[PASS] CircularRecruiterRing\n";
}

int main() {
    testCircularIntakeQueue();
    testUrgentReviewDeque();
    testInterviewWaitingQueue();
    testInterviewPriorityQueue();
    testDemergeAndMerge();
    testCircularRecruiterRing();
    cout << "\nAll Member 3 tests PASSED!\n";
    return 0;
}
