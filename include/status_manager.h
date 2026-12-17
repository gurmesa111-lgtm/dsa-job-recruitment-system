#pragma once
#include "models.h"
#include "stack_undo_redo.h"

// Doubly Linked List node storing one submitted job application
struct ApplicationNode {
    Application data;
    ApplicationNode* prev;
    ApplicationNode* next;
};

// Doubly Linked List node storing one historical status change
struct AuditNode {
    StatusChangeRecord rec;
    AuditNode* prev;
    AuditNode* next;
};

const char* statusToString(ApplicationStatus st);

// Chapter 3 (DLL) + Chapter 4 (Two-Stack Undo/Redo US & RS)
class StatusManager {
private:
    ApplicationNode* head;
    ApplicationNode* tail;
    int appCount;

    StatusActionStack undoStack; // US
    StatusActionStack redoStack; // RS

    AuditNode* auditHead;
    AuditNode* auditTail;

    void addAudit(const StatusChangeRecord& rec);

public:
    StatusManager();
    ~StatusManager();

    bool addApplicationRecord(const Application& app);
    bool hasApplied(int applicantID, int vacancyID) const;
    Application* findApplicationByID(int appID);
    bool updateStatus(int appID, ApplicationStatus newStatus, const char* reason);
    bool undoLastStatusChange();
    bool redoLastStatusChange();

    int getApplicationCount() const;
    int getUndoCount() const;
    int getRedoCount() const;
    void displayApplicationsByStatus(ApplicationStatus st) const;
    void displayAuditLogBackward() const;
};
