#include <cassert>
#include <iostream>
#include "application_queue.h"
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

int main() {
    testCircularIntakeQueue();
    testUrgentReviewDeque();
    testInterviewWaitingQueue();
    testInterviewPriorityQueue();
    cout << "\nAll Step 1-3 tests PASSED!\n";
    return 0;
}
