#include "status_manager.h"
#include <iostream>

static void copyStr(char dst[], const char* src, int maxLen) {
    int i = 0;
    if (src != nullptr) {
        while (src[i] != '\0' && i < maxLen - 1) {
            dst[i] = src[i];
            i++;
        }
    }
    dst[i] = '\0';
}

const char* statusToString(ApplicationStatus st) {
    switch (st) {
        case STATUS_SUBMITTED:           return "SUBMITTED";
        case STATUS_SCREENING:           return "SCREENING";
        case STATUS_SHORTLISTED:         return "SHORTLISTED";
        case STATUS_INTERVIEW_SCHEDULED: return "INTERVIEW_SCHEDULED";
        case STATUS_OFFERED:             return "OFFERED";
        case STATUS_HIRED:               return "HIRED";
        case STATUS_REJECTED:            return "REJECTED";
        case STATUS_WITHDRAWN:           return "WITHDRAWN";
        default:                         return "UNKNOWN";
    }
}

StatusManager::StatusManager() {
    head = tail = nullptr;
    auditHead = auditTail = nullptr;
    appCount = 0;
}

StatusManager::~StatusManager() {
    while (head != nullptr) {
        ApplicationNode* tmp = head;
        head = head->next;
        delete tmp;
    }
    while (auditHead != nullptr) {
        AuditNode* tmp = auditHead;
        auditHead = auditHead->next;
        delete tmp;
    }
}

void StatusManager::addAudit(const StatusChangeRecord& rec) {
    AuditNode* node = new AuditNode{rec, auditTail, nullptr};
    if (auditTail != nullptr) auditTail->next = node;
    else auditHead = node;
    auditTail = node;
}

bool StatusManager::hasApplied(int applicantID, int vacancyID) const {
    for (ApplicationNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.applicantID == applicantID && cur->data.vacancyID == vacancyID) {
            return true;
        }
    }
    return false;
}

Application* StatusManager::findApplicationByID(int appID) {
    for (ApplicationNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.applicationID == appID) return &cur->data;
    }
    return nullptr;
}

bool StatusManager::addApplicationRecord(const Application& app) {
    if (findApplicationByID(app.applicationID) != nullptr) return false;
    if (hasApplied(app.applicantID, app.vacancyID)) return false;

    ApplicationNode* node = new ApplicationNode{app, tail, nullptr};
    if (tail != nullptr) tail->next = node;
    else head = node;
    tail = node;
    appCount++;
    return true;
}

bool StatusManager::updateStatus(int appID, ApplicationStatus newStatus, const char* reason) {
    Application* app = findApplicationByID(appID);
    if (app == nullptr || app->status == newStatus) return false;
    if (app->status == STATUS_HIRED || app->status == STATUS_REJECTED) {
        std::cout << "Cannot change final status without Undo.\n";
        return false;
    }

    StatusChangeRecord rec{};
    rec.applicationID = appID;
    rec.oldStatus = app->status;
    rec.newStatus = newStatus;
    copyStr(rec.reason, reason, sizeof(rec.reason));
    copyStr(rec.timestamp, "2026-12-17", sizeof(rec.timestamp));

    app->status = newStatus;
    copyStr(app->lastUpdated, rec.timestamp, sizeof(app->lastUpdated));

    undoStack.push(rec);
    redoStack.makeEmpty(); // Clear redo history on new action (Ch. 4)
    addAudit(rec);
    return true;
}

bool StatusManager::undoLastStatusChange() {
    StatusChangeRecord rec{};
    if (!undoStack.pop(rec)) {
        std::cout << "Nothing to undo.\n";
        return false;
    }
    Application* app = findApplicationByID(rec.applicationID);
    if (app == nullptr) return false;

    app->status = rec.oldStatus;
    redoStack.push(rec);

    StatusChangeRecord audit = rec;
    audit.oldStatus = rec.newStatus;
    audit.newStatus = rec.oldStatus;
    copyStr(audit.reason, "UNDO", sizeof(audit.reason));
    addAudit(audit);
    return true;
}

bool StatusManager::redoLastStatusChange() {
    StatusChangeRecord rec{};
    if (!redoStack.pop(rec)) {
        std::cout << "Nothing to redo.\n";
        return false;
    }
    Application* app = findApplicationByID(rec.applicationID);
    if (app == nullptr) return false;

    app->status = rec.newStatus;
    undoStack.push(rec);

    StatusChangeRecord audit = rec;
    copyStr(audit.reason, "REDO", sizeof(audit.reason));
    addAudit(audit);
    return true;
}

int StatusManager::getApplicationCount() const { return appCount; }
int StatusManager::getUndoCount() const { return undoStack.getSize(); }
int StatusManager::getRedoCount() const { return redoStack.getSize(); }

void StatusManager::displayApplicationsByStatus(ApplicationStatus st) const {
    std::cout << "\n--- Status: " << statusToString(st) << " ---\n";
    int shown = 0;
    for (ApplicationNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.status == st) {
            std::cout << "App #" << cur->data.applicationID
                      << " | Applicant #" << cur->data.applicantID
                      << " | Vacancy #" << cur->data.vacancyID << "\n";
            shown++;
        }
    }
    if (shown == 0) std::cout << "(none)\n";
}

void StatusManager::displayAuditLogBackward() const {
    std::cout << "\n--- Audit Trail (Newest First) ---\n";
    if (auditTail == nullptr) {
        std::cout << "(no status changes yet)\n";
        return;
    }
    for (AuditNode* cur = auditTail; cur != nullptr; cur = cur->prev) {
        std::cout << "App #" << cur->rec.applicationID << ": "
                  << statusToString(cur->rec.oldStatus) << " -> "
                  << statusToString(cur->rec.newStatus)
                  << " (" << cur->rec.reason << ")\n";
    }
}
