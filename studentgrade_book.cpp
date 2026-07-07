#include<iostream>
#include<fstream>
#include<iomanip>
using namespace std;

// Using struct 
struct Student{
    string id;
    string name;
    float marks[5];
    float total;
    float average;
    float gpa;
    char grade;
};

// Global array of students - max 100 students
Student students[100];
int StudentCount = 0; // Tracks total number of students

// Converts GPA to letter grade based on 4.0 scale
char AssignGrade(float gpa){
    if(gpa >= 3.5)
        return 'A';
    else if(gpa >= 3.0)
        return 'B';
    else if(gpa >= 2.0)
        return 'C';
    else if(gpa >= 1.0)
        return 'D';
    else
        return 'F';
}

// Converts average percentage to GPA on 4.0 scale
float CalculateGPA(float average){
    return (average / 100) * 4;
}

// Saves all student records to students.txt file
void SaveToFile(){
    ofstream file("students.txt");
    if(!file){
        cout << "Error opening file.\n";
        return;
    }
    file << StudentCount << endl;

    for(int i = 0; i < StudentCount; i++){
        file << students[i].id << endl;
        file << students[i].name << endl;
        for(int j = 0; j < 5; j++){
            file << students[i].marks[j] << " ";
        }
        file << endl;
        file << students[i].total << endl;
        file << students[i].average << endl;
        file << students[i].gpa << endl;
        file << students[i].grade << endl;
    }
    file.close();
}

// Loads student records from students.txt on program start
void LoadFromFile(){
    ifstream file("students.txt");
    if(!file){
        return;
    }

    file >> StudentCount;
    if(StudentCount > 100) StudentCount = 100; // Prevent overflow
    file.ignore();

    for(int i = 0; i < StudentCount; i++){
        getline(file, students[i].id);
        getline(file, students[i].name);

        for(int j = 0; j < 5; j++){
            file >> students[i].marks[j];
        }

        file >> students[i].total >> students[i].average
             >> students[i].gpa >> students[i].grade;
        file.ignore(); // Consume newline after grade
    }
    file.close();
}

// Adds a new student record
void AddStudent(){
    if(StudentCount >= 100){
        cout << "Database full. Cannot add more students.\n";
        return;
    }

    students[StudentCount].total = 0;

    cout << "Enter Student Id: ";
    cin >> students[StudentCount].id;

    cout << "Enter Student name: ";
    cin.ignore();
    getline(cin, students[StudentCount].name);

    // Input marks for 5 subjects with validation
    for(int i = 0; i < 5; i++){
        do{
            cout << "Enter marks for subject " << (i+1) << " (0-100): ";
            cin >> students[StudentCount].marks[i];
        } while(students[StudentCount].marks[i] < 0 || students[StudentCount].marks[i] > 100);

        students[StudentCount].total += students[StudentCount].marks[i];
    }

    // Calculate average, GPA, and grade
    students[StudentCount].average = students[StudentCount].total / 5;
    students[StudentCount].gpa = CalculateGPA(students[StudentCount].average);
    students[StudentCount].grade = AssignGrade(students[StudentCount].gpa);

    // Display report for the student just added
    cout << "\n=======STUDENT REPORT ========\n";
    cout << "ID : " << students[StudentCount].id << endl;
    cout << "Name : " << students[StudentCount].name << endl;
    cout << "Total Marks : " << students[StudentCount].total << endl;
    cout << "Average : " << students[StudentCount].average << endl;
    cout << "Gpa : " << fixed << setprecision(2) << students[StudentCount].gpa << endl;
    cout << "Grade : " << students[StudentCount].grade << endl;

    StudentCount++;
    SaveToFile();
}

// Displays all students in tabular format
void ViewAllStudents() {
    if(StudentCount == 0){
        cout << "No students.\n";
        return;
    }

    cout << "\nID\t\tName\t\tTotal\tAverage\tGPA\tGrade\n";
    cout << "-------------------------------------------------------------\n";

    for(int i = 0; i < StudentCount; i++){
        cout << students[i].id << "\t\t"
             << students[i].name << "\t\t"
             << students[i].total << "\t"
             << students[i].average << "\t"
             << fixed << setprecision(2) << students[i].gpa << "\t"
             << students[i].grade << endl;
    }
}

// Searches student by ID or name
void SearchStudents() {
    string search;
    cout << "Enter ID or Name: ";
    cin.ignore();
    getline(cin, search);

    bool found = false;
    for (int i = 0; i < StudentCount; i++) {
        if (students[i].id == search || students[i].name == search) {
            cout << "\nFound!\nID: " << students[i].id
                 << "\nName: " << students[i].name
                 << "\nGPA: " << fixed << setprecision(2) << students[i].gpa
                 << "\nGrade: " << students[i].grade << "\n";
            found = true;
            break;
        }
    }
    if (!found)
        cout << "Not found.\n";
}

// Updates marks for an existing student using ID
void UpdateMarks() {
    string id;
    cout << "Enter ID to update: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < StudentCount; i++) {
        if (students[i].id == id) {
            found = true;
            cout << "Enter new marks for 5 subjects:\n";
            students[i].total = 0;

            for (int j = 0; j < 5; j++) {
                do{
                    cout << "Enter marks for Subject " << j+1 << " (0-100): ";
                    cin >> students[i].marks[j];
                } while(students[i].marks[j] < 0 || students[i].marks[j] > 100);

                students[i].total += students[i].marks[j];
            }

            students[i].average = students[i].total / 5;
            students[i].gpa = CalculateGPA(students[i].average);
            students[i].grade = AssignGrade(students[i].gpa);
            SaveToFile();
            cout << "Updated!\n";
            break;
        }
    }
    if (!found)
        cout << "ID not found.\n";
}

// Shows class-wide stats: average GPA, highest, lowest
void ClassStatistics() {
    if(StudentCount == 0){
        cout << "No students available.\n";
        return;
    }

    float Class_total = 0;
    float high = students[0].gpa;
    float low = students[0].gpa;
    int hiIndex = 0;
    int loIndex = 0;

    for (int i = 0; i < StudentCount; i++) {
        Class_total += students[i].gpa;

        if (students[i].gpa > high) {
            high = students[i].gpa;
            hiIndex = i;
        }
        if (students[i].gpa < low) {
            low = students[i].gpa;
            loIndex = i;
        }
    }

    cout << "\nClass Average GPA: " << fixed << setprecision(2) << Class_total / StudentCount;
    cout << "\nHighest: " << students[hiIndex].name << " (" << high << ")";
    cout << "\nLowest : " << students[loIndex].name << " (" << low << ")\n";
}

// Sorts students by GPA descending - now just swap whole structs
void RankStudents() {
    if(StudentCount == 0){
        cout << "No students available.\n";
        return;
    }

    // Bubble sort - swap whole struct instead of 7 arrays
    for(int i = 0; i < StudentCount - 1; i++){
        for(int j = i + 1; j < StudentCount; j++){
            if(students[j].gpa > students[i].gpa){
                swap(students[i], students[j]); 
            }
        }
    }

    cout << "\n===== STUDENT RANKING =====\n";
    for(int i = 0; i < StudentCount; i++){
        cout << "Rank " << i+1 << " : "
             << students[i].name
             << " GPA = " << fixed << setprecision(2) << students[i].gpa << endl;
    }
    SaveToFile();
}

// Calculates average marks for each subject across all students
void SubjectWiseAverage(){
    if(StudentCount == 0){
        cout << "No students available.\n";
        return;
    }

    cout << "\n===== SUBJECT AVERAGES =====\n";

    for(int sub = 0; sub < 5; sub++){
        float sum = 0;
        for(int i = 0; i < StudentCount; i++){
            sum += students[i].marks[sub];
        }
        cout << "Subject " << sub+1 << " Average = " << sum / StudentCount << endl;
    }
}

// Counts how many students passed vs failed
void PassFailRatio(){
    if(StudentCount == 0){
        cout << "No students available.\n";
        return;
    }

    int pass = 0;
    int fail = 0;

    for(int i = 0; i < StudentCount; i++){
        if(students[i].gpa >= 2.0)
            pass++;
        else
            fail++;
    }

    cout << "\n===== PASS FAIL REPORT =====\n";
    cout << "Passed Students : " << pass << endl;
    cout << "Failed Students : " << fail << endl;
}

// Exports summary report to Report.txt file
void ExportReport(){
    if(StudentCount == 0){
        cout << "No students available.\n";
        return;
    }

    ofstream report("Report.txt");
    if(!report){
        cout << "Error creating report file.\n";
        return;
    }

    report << "===== TOPPER LIST =====\n";
    float highest = students[0].gpa;
    for(int i = 0; i < StudentCount; i++){
        if(students[i].gpa > highest)
            highest = students[i].gpa;
    }
    for(int i = 0; i < StudentCount; i++){
        if(students[i].gpa == highest){
            report << students[i].id << " "
                   << students[i].name << " "
                   << fixed << setprecision(2) << students[i].gpa << endl;
        }
    }

    report << "\n===== SUBJECT AVERAGES =====\n";
    for(int sub = 0; sub < 5; sub++){
        float sum = 0;
        for(int i = 0; i < StudentCount; i++){
            sum += students[i].marks[sub];
        }
        report << "Subject " << sub+1 << " Average = " << sum / StudentCount << endl;
    }

    int pass = 0;
    int fail = 0;
    for(int i = 0; i < StudentCount; i++){
        if(students[i].gpa >= 2.0)
            pass++;
        else
            fail++;
    }

    report << "\n===== PASS FAIL RATIO =====\n";
    report << "Passed = " << pass << endl;
    report << "Failed = " << fail << endl;

    report.close();
    cout << "Report exported successfully.\n";
}

// Displays students with the highest GPA
void TopperList(){
    if(StudentCount == 0){
        cout << "No students available.\n";
        return;
    }

    float highest = students[0].gpa;
    for(int i = 1; i < StudentCount; i++){
        if(students[i].gpa > highest)
            highest = students[i].gpa;
    }

    cout << "\n===== TOPPER LIST =====\n";
    for(int i = 0; i < StudentCount; i++){
        if(students[i].gpa == highest){
            cout << "ID: " << students[i].id
                 << "\nName: " << students[i].name
                 << "\nGPA: " << fixed << setprecision(2) << students[i].gpa << endl;
        }
    }
}

int main(){
    LoadFromFile();
    int choice;

    cout << "+----------------------------------+\n";
    cout << "| STUDENT GRADEBOOK MENU |\n";
    cout << "+----------------------------------+\n";

    do {
        cout << "\n1. Add Student\n"
             << "2. View All Students\n"
             << "3. Search Student\n"
             << "4. Update Marks\n"
             << "5. Class Statistics\n"
             << "6. Rank Students\n"
             << "7. Subject Wise Average\n"
             << "8. Pass Fail Ratio\n"
             << "9. Export Report\n"
             << "10.Topper List\n"
             << "0. Exit\n"
             << "Enter choice: ";
        cin >> choice;

        switch(choice){
            case 1: AddStudent(); break;
            case 2: ViewAllStudents(); break;
            case 3: SearchStudents(); break;
            case 4: UpdateMarks(); break;
            case 5: ClassStatistics(); break;
            case 6: RankStudents(); break;
            case 7: SubjectWiseAverage(); break;
            case 8: PassFailRatio(); break;
            case 9: ExportReport(); break;
            case 10: TopperList(); break;
            case 0: cout << "GoodBye!\n"; break;
            default: cout << "Invalid choice\n";
        }
    } while(choice!= 0);

    return 0;
}
