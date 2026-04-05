#include <stdio.h>
#include <string.h>

#define MAX_SUBJECTS 20
#define MAX_PHASE_TESTS 5
#define MAX_NAME 50

// ─── Grade conversion ───────────────────────────────────────────────────────

float percentageToGradePoint(float p) {
    if (p >= 90) return 4.0f;
    if (p >= 80) return 3.7f;
    if (p >= 75) return 3.3f;
    if (p >= 70) return 3.0f;
    if (p >= 65) return 2.7f;
    if (p >= 60) return 2.3f;
    if (p >= 55) return 2.0f;
    if (p >= 50) return 1.7f;
    if (p >= 45) return 1.3f;
    if (p >= 40) return 1.0f;
    return 0.0f;
}

const char* letterGrade(float p) {
    if (p >= 90) return "A+";
    if (p >= 80) return "A ";
    if (p >= 75) return "B+";
    if (p >= 70) return "B ";
    if (p >= 65) return "C+";
    if (p >= 60) return "C ";
    if (p >= 55) return "D+";
    if (p >= 50) return "D ";
    if (p >= 40) return "E ";
    return "F ";
}

// ─── Input helpers ───────────────────────────────────────────────────────────

float inputMarks(const char* label, float maxMarks) {
    float m;
    printf("    Marks obtained in %-25s (out of %.0f): ", label, maxMarks);
    scanf("%f", &m);
    while (m < 0 || m > maxMarks) {
        printf("    Invalid! Enter a value between 0 and %.0f: ", maxMarks);
        scanf("%f", &m);
    }
    return m;
}

float inputWeight(const char* label) {
    float w;
    printf("    Credit weight for %-25s (%%): ", label);
    scanf("%f", &w);
    while (w <= 0 || w > 100) {
        printf("    Invalid! Enter a value between 1 and 100: ");
        scanf("%f", &w);
    }
    return w;
}

// ─── Subject structure ───────────────────────────────────────────────────────

typedef struct {
    char  name[MAX_NAME];
    int   creditHours;

    int   hasPhaseTests;
    int   hasWrittenExam;
    int   hasAssignment;

    int   numPhaseTests;
    float ptWeight[MAX_PHASE_TESTS];
    float ptMarks[MAX_PHASE_TESTS];
    float ptMax[MAX_PHASE_TESTS];

    float examWeight;
    float examMarks;
    float examMax;

    float assignWeight;
    float assignMarks;
    float assignMax;

    float finalPercentage;
    float gradePoint;
} Subject;

// ─── Calculate final % for a subject ────────────────────────────────────────

float computeFinalPercentage(Subject* s) {
    float total = 0.0f;
    for (int i = 0; i < s->numPhaseTests; i++)
        total += (s->ptMarks[i] / s->ptMax[i]) * s->ptWeight[i];
    if (s->hasWrittenExam)
        total += (s->examMarks / s->examMax) * s->examWeight;
    if (s->hasAssignment)
        total += (s->assignMarks / s->assignMax) * s->assignWeight;
    return total;
}

// ─── Input one subject ───────────────────────────────────────────────────────

void inputSubject(Subject* s, int idx) {
    printf("\n+-- Subject %d -----------------------------------------+\n", idx);

    printf("  Name        : ");
    scanf(" %[^\n]", s->name);

    printf("  Credit Hours: ");
    scanf("%d", &s->creditHours);
    while (s->creditHours <= 0) {
        printf("  Invalid! Enter a positive value: ");
        scanf("%d", &s->creditHours);
    }

    printf("\n  Exam structure for %s:\n", s->name);
    printf("    1. Phase Test(s) + Written Exam\n");
    printf("    2. Assignment only\n");
    printf("    3. Phase Test(s) + Written Exam + Assignment\n");
    printf("  Choice: ");

    int choice;
    scanf("%d", &choice);
    while (choice < 1 || choice > 3) {
        printf("  Invalid! Enter 1, 2, or 3: ");
        scanf("%d", &choice);
    }

    s->hasPhaseTests  = (choice == 1 || choice == 3);
    s->hasWrittenExam = (choice == 1 || choice == 3);
    s->hasAssignment  = (choice == 2 || choice == 3);
    s->numPhaseTests  = 0;

    float totalWeight = 0.0f;

    if (s->hasPhaseTests) {
        printf("\n  How many Phase Tests? ");
        scanf("%d", &s->numPhaseTests);
        while (s->numPhaseTests <= 0 || s->numPhaseTests > MAX_PHASE_TESTS) {
            printf("  Invalid! Enter 1 to %d: ", MAX_PHASE_TESTS);
            scanf("%d", &s->numPhaseTests);
        }

        printf("\n  --- Phase Test Details ---\n");
        for (int i = 0; i < s->numPhaseTests; i++) {
            char label[30];
            sprintf(label, "Phase Test %d", i + 1);
            printf("\n  %s:\n", label);
            printf("    Max marks : ");
            scanf("%f", &s->ptMax[i]);
            s->ptWeight[i] = inputWeight(label);
            totalWeight   += s->ptWeight[i];
            s->ptMarks[i]  = inputMarks(label, s->ptMax[i]);
        }
    }

    if (s->hasWrittenExam) {
        printf("\n  --- Written Exam Details ---\n");
        printf("    Max marks : ");
        scanf("%f", &s->examMax);
        s->examWeight = inputWeight("Written Exam");
        totalWeight  += s->examWeight;
        s->examMarks  = inputMarks("Written Exam", s->examMax);
    }

    if (s->hasAssignment) {
        printf("\n  --- Assignment Details ---\n");
        printf("    Max marks : ");
        scanf("%f", &s->assignMax);
        s->assignWeight = inputWeight("Assignment");
        totalWeight    += s->assignWeight;
        s->assignMarks  = inputMarks("Assignment", s->assignMax);
    }

    if (totalWeight < 99.0f || totalWeight > 101.0f)
        printf("\n  WARNING: weights sum to %.1f%% (should be 100%%)\n", totalWeight);

    s->finalPercentage = computeFinalPercentage(s);
    s->gradePoint      = percentageToGradePoint(s->finalPercentage);

    printf("+------------------------------------------------------+\n");
}

// ─── Print result for one subject ───────────────────────────────────────────

void printSubjectResult(Subject* s) {
    printf("\n  %-35s  Cr:%-3d  Final: %5.2f%%  GP:%.1f  %s  %s\n",
           s->name, s->creditHours, s->finalPercentage,
           s->gradePoint, letterGrade(s->finalPercentage),
           s->finalPercentage >= 40 ? "PASS" : "FAIL");

    for (int i = 0; i < s->numPhaseTests; i++) {
        printf("    Phase Test %-2d : %5.1f / %5.1f  (weight %5.1f%%)  -> contrib %5.2f%%\n",
               i + 1, s->ptMarks[i], s->ptMax[i], s->ptWeight[i],
               (s->ptMarks[i] / s->ptMax[i]) * s->ptWeight[i]);
    }
    if (s->hasWrittenExam)
        printf("    Written Exam  : %5.1f / %5.1f  (weight %5.1f%%)  -> contrib %5.2f%%\n",
               s->examMarks, s->examMax, s->examWeight,
               (s->examMarks / s->examMax) * s->examWeight);
    if (s->hasAssignment)
        printf("    Assignment    : %5.1f / %5.1f  (weight %5.1f%%)  -> contrib %5.2f%%\n",
               s->assignMarks, s->assignMax, s->assignWeight,
               (s->assignMarks / s->assignMax) * s->assignWeight);
}

// ─── Main ────────────────────────────────────────────────────────────────────

int main() {
    int n;
    Subject subjects[MAX_SUBJECTS];

    printf("==============================================\n");
    printf("       STUDENT GPA CALCULATOR\n");
    printf("  Phase Tests / Written Exam / Assignment\n");
    printf("==============================================\n\n");

    printf("Number of subjects: ");
    scanf("%d", &n);
    while (n <= 0 || n > MAX_SUBJECTS) {
        printf("Invalid! Enter 1 to %d: ", MAX_SUBJECTS);
        scanf("%d", &n);
    }

    for (int i = 0; i < n; i++)
        inputSubject(&subjects[i], i + 1);

    printf("\n==============================================\n");
    printf("              FINAL RESULTS\n");
    printf("==============================================\n");

    float totalWeightedGP = 0.0f;
    int   totalCredits    = 0;
    float totalPercentage = 0.0f;
    int   failCount       = 0;

    for (int i = 0; i < n; i++) {
        printSubjectResult(&subjects[i]);
        totalWeightedGP += subjects[i].gradePoint * subjects[i].creditHours;
        totalCredits    += subjects[i].creditHours;
        totalPercentage += subjects[i].finalPercentage;
        if (subjects[i].finalPercentage < 40) failCount++;
    }

    float gpa        = totalWeightedGP / totalCredits;
    float avgPercent = totalPercentage / n;

    printf("\n----------------------------------------------\n");
    printf("  Total Credit Hours   : %d\n",   totalCredits);
    printf("  Average Percentage   : %.2f%%\n", avgPercent);
    printf("  GPA (4.0 Scale)      : %.2f\n",  gpa);
    printf("  Overall Grade        : %s\n",    letterGrade(avgPercent));
    printf("  Failed Subjects      : %d\n",    failCount);
    printf("  Overall Result       : %s\n",
           failCount == 0 ? "PASS - Well done!" : "FAIL - Keep pushing!");
    printf("==============================================\n");

    return 0;
}