#pragma once
#include <string>
using namespace std;

const int MAX_SKILLS = 10;

enum ApplicationStatus {
    STATUS_SUBMITTED = 0,
    STATUS_SCREENING = 1,
    STATUS_SHORTLISTED = 2,
    STATUS_INTERVIEW_SCHEDULED = 3,
    STATUS_OFFERED = 4,
    STATUS_HIRED = 5,
    STATUS_REJECTED = 6,
    STATUS_WITHDRAWN = 7
};

struct Applicant {
    int applicantID;                 // Unique numeric ID (e.g., 1001)
    char fullName[60];
    char email[60];
    char phone[20];
    char educationLevel[30];         // "BSc", "MSc", "PhD", "Diploma"
    double gpa;                      // 0.0 - 4.0
    int yearsExperience;             // >= 0
    char skills[MAX_SKILLS][30];     // e.g., {"C++", "DSA", "SQL"}
    int skillCount;
    double qualificationScore;       // Computed by Member 6 / Ranking Engine
    char registeredDate[12];         // "YYYY-MM-DD"
    bool isActive;
};

struct JobVacancy {
    int vacancyID;                   // Unique numeric ID (e.g., 2001)
    char title[60];
    char department[40];             // e.g., "Software Engineering"
    char requiredEducation[30];
    double minGPA;
    int minExperience;
    char requiredSkills[MAX_SKILLS][30];
    int reqSkillCount;
    double salaryMin;
    double salaryMax;
    int openingsCount;               // Number of open positions
    char deadline[12];               // "YYYY-MM-DD"
    bool isOpen;
};

struct Application {
    int applicationID;               // Unique numeric ID (e.g., 3001)
    int applicantID;                 // Foreign key -> Applicant
    int vacancyID;                   // Foreign key -> JobVacancy
    ApplicationStatus status;
    double matchScore;               // Score for this specific vacancy
    int priorityTier;                // 1=Referral/Urgent, 2=Senior, 3=General
    int assignedRecruiterID;         // Assigned via Circular List (Member 3)
    char submittedDate[12];          // "YYYY-MM-DD"
    char lastUpdated[12];
};

struct Recruiter {
    int recruiterID;
    char name[50];
    char specialtyDept[40];
    int assignedCount;
};

struct StatusChangeRecord {
    int applicationID;
    ApplicationStatus oldStatus;
    ApplicationStatus newStatus;
    char reason[80];
    char timestamp[20];
};
