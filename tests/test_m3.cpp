#include <iostream>
#include "application_queue.h"

using namespace std;

int main() {

    CircularIntakeQueue queue;

    Application app1 = {};
    Application app2 = {};
    Application app3 = {};
    Application removed = {};

    app1.applicationID = 3001;
    app2.applicationID = 3002;
    app3.applicationID = 3003;

    queue.enqueue(app1);
    queue.enqueue(app2);
    queue.enqueue(app3);

    cout << "Queue size: " << queue.getSize() << endl;

    queue.display();

    cout << "\nRemoving first application...\n";

    queue.dequeue(removed);

    cout << "Removed ID: "
         << removed.applicationID << endl;

    cout << "\nRemaining applications:\n";

    queue.display();

    return 0;
}
