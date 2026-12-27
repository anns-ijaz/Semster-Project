#include <iostream>
#include <string>
#include<conio.h>
using namespace std;
//user defined functions prototypes
void interface();
void input();
void display();
void update(); // incomplete In process
void update();
void ThankYou();
void roomAvailability(); // used help of disscussion and Ai
bool Adminlogin(string userName,string pass);
int adminMenu();
int staff_details();
int startmenu();
int Payments();
int allotRoom();
int studentValidator(string userName,string pass);
int studentMenu();
void studentLogin();

// user defined datatypes
struct budget {
	int profit;
	int loss;
};
struct studentInfo {
	int roll;
	string name;
	string dep;
	string Cnic;
	string phone;
	string password;
};
// constants & global variables
string AdminUser,AdminCre;
int stuUser,stuCre;
const string Admin = "C.admin@";
const string AdminPass = "Hostel-C-3101";
const int MAX_Rooms = 10;
int rooms[MAX_Rooms][2] = {0};   // roll number in each slot, 0 = empty

const int MAX_students = 10;
studentInfo students[MAX_students];
int total = 0;
// MAIN FUNCTION 
int main() {
	interface();
	int again = 1;

	do {
		int result = startmenu();

		if (result == 1) {
			cout << "Enter  admin username : ";
			cin >> AdminUser;
			cout << "Enter  admin password : ";
			cin >> AdminCre;

			if (Adminlogin(AdminUser, AdminCre)) {
				int choice = 1;
				do {
					int Mchoice = adminMenu();

					if (Mchoice == 0) break;
					else if (Mchoice == 1) input();
					else if (Mchoice == 2) allotRoom();
					else if (Mchoice == 3) roomAvailability();
					else if (Mchoice == 4) update();
					else if (Mchoice == 5) Payments();
					else if (Mchoice == 6) display();
					else if (Mchoice == 7) staff_details();
					else cout << "Invalid choice" << endl;

					cout << "YOU WANT TO CONTINUE PRESS 1 OTHERWISE 0" << endl << " ENTER CHOICE";
					cin >> choice;
					system("cls");
				} while (choice == 1);
			}
		} else if (result == 2) {
			studentLogin();
		}

		cout << endl << "PRESS 1 FOR MAIN MENU OR 0 TO EXIT" << endl << " ENTER CHOICE";
		cin >> again;
		system("cls");
	} while (again == 1);

	ThankYou();
	return 0;
}


// STUDENT  VALIDATOR
int studentValidator(string userName,string pass) {
	for (int i = 0; i < total; i++) {
		string correctUser = to_string(students[i].roll) + "hostelc@.uet.com";
		if (userName == correctUser && pass == students[i].password) {
			return i;
		}
	}
	return -1;
}

// STUDENT MODULE 2 : MENU
int studentMenu() {
	int choice;
	cout << "\n------------- STUDENT MENU -------------" << endl;
	cout << "  1. Your details" << endl;
	cout << "  2. Bill details" << endl;
	cout << "  3. Hostel rules" << endl;
	cout << "  0. Logout" << endl;
	cout << "Enter choice : ";
	cin >> choice;
	return choice;
}

// STUDENT MODULE 3 : LOGIN AND OPTIONS
void studentLogin() {
	string userName, pass;
	cout << "Enter student username : ";
	cin >> userName;
	cout << "Enter student password : ";
	cin >> pass;

	int i = studentValidator(userName, pass);
	if (i == -1) {
		cout << "Wrong username or password" << endl;
		return;
	}
	cout << "Login successful. Welcome " << students[i].name << endl;

	int choice;
	do {
		choice = studentMenu();
		if (choice == 1) {
			cout << "Roll No    : " << students[i].roll << endl;
			cout << "Name       : " << students[i].name << endl;
			cout << "Department : " << students[i].dep << endl;
			cout << "CNIC       : " << students[i].Cnic << endl;
			cout << "Phone      : " << students[i].phone << endl;
		} else if (choice == 2) {
			cout << "Hostel Rent : 7000" << endl;
			cout << "Mess Bill   : 5000" << endl;
			cout << "Total       : 12000" << endl;
			cout << "Submit the bill before the 15th of next month." << endl;
		} else if (choice == 3) {
			cout << "ALLOWED     : Study, common room, visitors in visiting hours" << endl;
			cout << "NOT ALLOWED : Smoking, drugs, weapons, loud noise, overnight guests" << endl;
		} else if (choice != 0) {
			cout << "Invalid choice" << endl;
		}
	} while (choice != 0);
}


// ADMIN INPUT FUNCTION
void input() {
	if (total >= MAX_students) {
		cout << "No space for more students.\n";
		return;
	}

	int choice = 1;

	do {
		cout << "Student no " << total + 1 << endl;
		cout << "Enter the roll number : ";
		cin >> students[total].roll;
		cout << "Enter the name : ";
		getline(cin >> ws, students[total].name);
		cout << "Enter the Department : ";
		getline(cin >> ws, students[total].dep);
		cout << "Enter the CNIC : ";
		cin >> students[total].Cnic;
		cout << "Enter the Phone : ";
		cin >> students[total].phone;
		cout << "Enter the Password : ";
		cin >> students[total].password;
		total++;
		cout << "Student registered successfully.\n";

		if (total == MAX_students) {
			cout << "No space for more students.\n";
			break;
		}

		cout << "Enter 1 to add another student or 0 to exit: ";
		cin >> choice;
	} while (choice == 1);
	system("cls");
	cout << "You have exited.\n";
}

// ADMIN OUTPUT FUNCTION
void display() {
	if (total == 0) {
		cout << "No students yet.\n";
		return;
	}
	for (int i = 0; i < total; i++) {
		cout << "\nRoll No    : " << students[i].roll;
		cout << "\nName       : " << students[i].name;
		cout << "\nDepartment : " << students[i].dep;
		cout << "\nCNIC       : " << students[i].Cnic;
		cout << "\nPhone      : " << students[i].phone << endl;
	}
}

// update STUDENTS details
void update() {
	int roll;
	cout << "Enter student roll number : ";
	cin >> roll;

	for (int i = 0; i < total; i++) {
		if (students[i].roll == roll) {
			cout<<"Student roll no found"<<endl;
			cout << "Student no " << i + 1 << endl;
			cout << "Enter the roll number : ";
			cin >> students[i].roll;
			cout << "Enter the name : ";
			getline(cin >> ws, students[i].name);
			cout << "Enter the Department : ";
			getline(cin >> ws, students[i].dep);
			cout << "Enter the CNIC : ";
			cin >> students[i].Cnic;
			cout << "Enter the Phone : ";
			cin >> students[i].phone;
			cout << "Enter the Password : ";
			cin >> students[i].password;

			cout << "The record is updated successfully" << endl;
			return;
		}
	}

	cout << "Student not found." << endl;
}

//WELCOME INTERFACE
void interface() {
	cout<<"RACHNA COLLEGE OF ENGINEERING AND TECHNOLOGY (GUJRANWALA)"<<endl;
	cout<<"     ( A constituent College of UET Lahore ) "<<endl<<endl;


	cout<<"======================================================================================="<<endl;
	cout <<"                   WELCOME TO HOSTEL MANGEMENT SYSTEM \n \t\t\t   (HMS)"<<endl;
	cout<<"======================================================================================="<<endl<<endl;

	cout<<"ENTER A CHARTER TO PROCEED"<<endl;
	getche();
	system("cls");


}
// admin login pannel
bool Adminlogin(string userName,string pass) {
	if(userName == Admin)
		if(pass == AdminPass) {
			cout<<"  welcome Admin you loged successfully"<<endl;
			return true;
		} else {
			cout<<"Wrong Pass"<<endl;
		} else {
		cout<<"Wrong Username"<<endl;
	}
	return false;
}

// FINISHING SCREEN
void ThankYou() {
	cout << ">===>>=====> >=>    >=>       >>       >==>    >=> >=>   >=>         >=>      >=>     >===>      >=>     >=>" << "\n";
	cout << "     >=>     >=>    >=>      >>=>      >> >=>  >=> >=>  >=>           >=>    >=>    >=>    >=>   >=>     >=>" << "\n";
	cout << "     >=>     >=>    >=>     >> >=>     >=> >=> >=> >=> >=>             >=> >=>    >=>        >=> >=>     >=>" << "\n";
	cout << "     >=>     >=====>>=>    >=>  >=>    >=>  >=>>=> >>=>>                 >=>      >=>        >=> >=>     >=>" << "\n";
	cout << "     >=>     >=>    >=>   >=====>>=>   >=>   > >=> >=>  >=>              >=>      >=>        >=> >=>     >=>" << "\n";
	cout << "     >=>     >=>    >=>  >=>      >=>  >=>    >>=> >=>   >=>             >=>        >=>     >=>  >=>     >=>" << "\n";
	cout << "     >=>     >=>    >=> >=>        >=> >=>     >=> >=>     >=>           >=>          >===>        >====>" << "\n";

	cout<<"THANK YOU FOR USING HMS  "<<endl;
}

// ASK YOU ARE ADMIN OR STUDENT
int startmenu() {
	cout<<" Press 1 for Admin login "<<endl<<" Press 2 for Student login "<<endl;
	int choice;
	cout << " Enter the choice from given menu : ";
	cin>>choice;
	if(choice ==1 || choice == 2) {
		system("cls");
		return choice;
	} else {
		cout<<"Your choice is invalid ";
	}
}



//ALLOT ROOM
// ROOM AVAILABILITY
void roomAvailability() {
	for (int i = 0; i < MAX_Rooms; i++) {
		int freeSlots = 0;
		if (rooms[i][0] == 0) freeSlots++;
		if (rooms[i][1] == 0) freeSlots++;
		cout << "Room " << i + 1 << " : " << freeSlots << " slot(s) free" << endl;
	}
}

// ALLOT ROOM
int allotRoom() {
	int roll, room;
	cout << "Enter student roll number : ";
	cin >> roll;

	bool found = false;
	for (int i = 0; i < total; i++) {
		if (students[i].roll == roll) found = true;
	}
	if (!found) {
		cout << "Student not found, add the student first." << endl;
		return 0;
	}

	for (int i = 0; i < MAX_Rooms; i++) {
		if (rooms[i][0] == roll || rooms[i][1] == roll) {
			cout << "Student already has room " << i + 1 << endl;
			return 0;
		}
	}

	roomAvailability();
	cout << "Enter room number (1-10) : ";
	cin >> room;

	if (room < 1 || room > MAX_Rooms) {
		cout << "Invalid room number." << endl;
	} else if (rooms[room - 1][0] == 0) {
		rooms[room - 1][0] = roll;
		cout << "Room allotted." << endl;
	} else if (rooms[room - 1][1] == 0) {
		rooms[room - 1][1] = roll;
		cout << "Room allotted." << endl;
	} else {
		cout << "Room is full." << endl;
	}
	return 0;
}

// ADMIN MENU
int adminMenu() {
	int choice ;
	do {
		cout << "---------------- HOSTEL ADMIN MENU ----------------" << endl;
		cout << "  1.ADD STUDENTS    " << endl; // paratially complete
		cout << "  2. Allot Room  "       << endl; // untouched
		cout << "  3. Room Availability "    << endl; // untouched
		cout << "  4. Update student   "      << endl; // untouched
		cout << "  5. Payments (Admin)  "<<endl ; // paratially complete
		cout<< "   6. show students  "   << endl; // complete
		cout<< "   7. staff details "   << endl; // complete
		cout<<"    0. Exit"   << endl; // Complete
		cout << "--------------------------------------------------" << endl << endl;
		cout<<"Enter choice :";
		cin>>choice;
	} while(choice < 0);
	return choice;
}

// STAFF DETAILS
int staff_details() {

	cout << "\t\tHOSTEL STAFF LIST AND SALARY\n\n";

	cout << "Designation\t\tName\t\tSalary\t\tHome Town\n";

	cout << "Admin(Warden)\t\tAwais engineer\t50000\t\tGujranwala\n";

	cout << "Cook\t\t\tAli\t\t30000\t\tLahore\n";

	cout << "Guard\t\t\tSaif\t\t25000\t\tKamoke\n";

	cout << "Cleaner\t\t\tBilal\t\t25000\t\tSadhoke\n";

	return 0;
}

// simple Payments calculations

int Payments() {
	budget Hos_C;
	int budget,spending,MessSpending,bills,saving = 10000;
	cout<< "Enter Total Monthly Budget  : ";
	cin>>budget;

	cout<<"Enter the spending of the month : ";
	cin>>spending;

	cout<<"Enter the bills";
	cin>>bills;

	cout<<"Enter the Mess spending ";
	cin>>MessSpending;

	Hos_C.profit = budget-spending;
	cout<<"Your profit is "<<Hos_C.profit<<endl;
	cout<<"Your new saving is :"<<saving+(Hos_C.profit)<<endl;
	saving = saving+(Hos_C.profit);
	//Loss calculation
	if (Hos_C.profit<0) {
		Hos_C.loss = budget-spending;
		cout<<"Your loss this month is :"<<Hos_C.loss;
	}

	return 0;
}
