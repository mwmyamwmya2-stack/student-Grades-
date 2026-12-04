
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// الكلاسات
// ================= OOP PART =================
// كلاس Student: الطالب، بيشيل الاسم والمواد والدرجات (كل مادة ليها درجة في نفس الرقم)
class Student
{
public:
    string name;
    vector<string> subjects;
    vector<double> grades;

    // بتسجل درجة لمادة معينة
    void addGrade(string subject, double grade)
    {
        // لو المادة موجودة قبل كدا، بنعدل درجتها بس
        // if the subject already exists, update its grade
        for (int i = 0; i < subjects.size(); i++)
        {
            if (subjects[i] == subject)
            {
                grades[i] = grade;
                return;
            }
        }
        // لو المادة جديدة، بنضيفها هي ودرجتها
        subjects.push_back(subject);
        grades.push_back(grade);
    }

    // بتحسب متوسط الدرجات
    double getAverage()
    {
        // لو مفيش درجات نرجع 0 عشان منقسمش على صفر
        if (grades.size() == 0)
            return 0;
        // بنجمع كل الدرجات وبنقسم على عددها
        double sum = 0;
        for (int i = 0; i < grades.size(); i++)
            sum += grades[i];
        return sum / grades.size();
    }

    // بترجع التقدير (letter grade) على حسب المتوسط
    char getLetterGrade()
    {
        double avg = getAverage();
        if (avg >= 85) return 'A';
        if (avg >= 75) return 'B';
        if (avg >= 65) return 'C';
        if (avg >= 50) return 'D';
        return 'F';
    }

    // بتطبع تقرير الطالب: المواد والمتوسط والتقدير
    void printReport()
    {
        cout << "Student: " << name << endl;
        for (int i = 0; i < subjects.size(); i++)
            cout << subjects[i] << ": " << grades[i] << endl;
        // لو مفيش درجات نطبع رسالة ونخرج
        if (grades.size() == 0)
        {
            cout << "No grades recorded." << endl;
            return;
        }
        // fixed و setprecision بيخلوا المتوسط يتطبع برقم عشري واحد
        cout << fixed << setprecision(1);
        cout << "Average: " << getAverage() << endl;
        // بنرجع الطباعة للوضع العادي
        cout.unsetf(ios::fixed);
        cout << "Grade: " << getLetterGrade() << endl;
    }
};

// فانكشنز مساعدة
// ================= HELPERS =================
// بتدور على طالب بالاسم، وبترجع مكانه أو -1 لو مش موجود
int findStudent(vector<Student>& students, string name)
{
    for (int i = 0; i < students.size(); i++)
        if (students[i].name == name)
            return i;
    return -1;
}

// ================= MAIN =================
int main()
{
    // قايمة كل الطلبة
    vector<Student> students;
    // choice اختيار المنيو
    int choice;

    cout << "=== Student Grades System ===" << endl;
    // لوب المنيو: بتكمل لحد ما المستخدم يختار 4 (Exit)
    do
    {
        cout << "1. Add Student" << endl;
        cout << "2. Record Grade" << endl;
        cout << "3. Display Report" << endl;
        cout << "4. Exit" << endl;
        cout << "Choose an option: ";
        // لو دخل حاجة مش رقم، بننضف الإدخال ونخلي choice = 0
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
        }
        cin.ignore(10000, '\n');

        // اختيار 1: إضافة طالب
        if (choice == 1)
        {
            Student s;
            cout << "Enter student name: ";
            getline(cin, s.name);
            // لو الاسم موجود قبل كدا منضيفوش تاني
            if (findStudent(students, s.name) != -1)
                cout << "Student already exists." << endl;
            else
            {
                students.push_back(s);
                cout << "Student \"" << s.name << "\" added." << endl;
            }
        }
        // اختيار 2: تسجيل درجة لمادة
        else if (choice == 2)
        {
            string name, subject;
            double grade;
            cout << "Enter student name: ";
            getline(cin, name);
            int index = findStudent(students, name);
            // لو الطالب مش موجود نرجع للمنيو
            if (index == -1)
            {
                cout << "Student not found." << endl;
                continue;
            }
            cout << "Enter subject: ";
            getline(cin, subject);
            cout << "Enter grade: ";
            // الدرجة لازم تكون رقم من 0 لـ 100
            if (!(cin >> grade) || grade < 0 || grade > 100)
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid grade (0-100)." << endl;
                continue;
            }
            cin.ignore(10000, '\n');
            // بنسجل الدرجة عند الطالب
            students[index].addGrade(subject, grade);
            cout << "Grade recorded." << endl;
        }
        // اختيار 3: عرض التقرير
        else if (choice == 3)
        {
            if (students.size() == 0)
                cout << "No students yet." << endl;
            // total و counted عشان نحسب متوسط الفصل كله
            double total = 0;
            int counted = 0;
            // لوب بتطبع تقرير كل طالب
            for (int i = 0; i < students.size(); i++)
            {
                students[i].printReport();
                cout << endl;
                // بنحسب في متوسط الفصل الطلبة اللي عندهم درجات بس
                if (students[i].grades.size() > 0)
                {
                    total += students[i].getAverage();
                    counted++;
                }
            }
            // بنطبع متوسط الفصل
            if (counted > 0)
                cout << "Class average: " << fixed << setprecision(1) << total / counted << endl;
            cout.unsetf(ios::fixed);
        }
        // اختيار 4: خروج
        else if (choice == 4)
        {
            cout << "Goodbye!" << endl;
        }
        // أي اختيار تاني غلط
        else
        {
            cout << "Invalid option." << endl;
        }
    } while (choice != 4);

    return 0;
}
