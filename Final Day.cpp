#include <iostream>
#include <string>
#include <sstream>
#include <limits>
#include <cstdlib>
using namespace std;

// CORE DSA 1: Circular Doubly Linked List
struct Book {
    int id;
    string title;
    string author;
    bool available;
    string issuedTo;
    Book* next;
    Book* prev;
};

// CORE DSA 2: Stack (dynamic-array-based activity history)
struct Activity {
    int bookID;
    string title;
    string activityType;
    string studentName;
};

// CORE DSA 3: Queue (linked waiting list)
struct QueueNode {
    int bookID;
    string studentName;
    QueueNode* next;
};

// CORE DSA 5: Singly Linked List (staff records)
struct Staff {
    int staffID;
    string name;
    string designation;
    string contact;
    Staff* next;
};

Book* head = nullptr;
Book* tail = nullptr;

// Dynamic array used only as the storage of the Activity Stack.
Activity* activityStack = nullptr;
int top = -1;
int activityCapacity = 0;

QueueNode* front = nullptr;
QueueNode* rear = nullptr;

Staff* staffHead = nullptr;

// ---------- INPUT VALIDATION HELPERS ----------

void cleanupMemory();

// Reads a complete integer line and rejects letters, decimals, and extra characters.
int readInt(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            cout << "\nInput ended. Exiting safely.\n";
            cleanupMemory();
            std::exit(0);
        }

        stringstream input(line);
        int value;
        char extra;

        if (input >> value && !(input >> extra)) {
            return value;
        }

        cout << "Invalid input. Please enter a whole number.\n";
    }
}

// Reads a non-empty line. Spaces at the beginning/end are removed.
string readNonEmptyLine(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) {
            cout << "\nInput ended. Exiting safely.\n";
            return "";
        }

        size_t first = value.find_first_not_of(" \t\r\n");
        if (first != string::npos) {
            size_t last = value.find_last_not_of(" \t\r\n");
            return value.substr(first, last - first + 1);
        }

        cout << "This field cannot be empty. Please try again.\n";
    }
}

// ---------- BASIC DSA OPERATIONS ----------

bool isBookListEmpty() {
    return head == nullptr;
}

bool isActivityStackEmpty() {
    return top == -1;
}

bool isQueueEmpty() {
    return front == nullptr;
}

Book* findBook(int bookID) {
    if (isBookListEmpty()) {
        return nullptr;
    }

    Book* current = head;
    do {
        if (current->id == bookID) {
            return current;
        }
        current = current->next;
    } while (current != head);

    return nullptr;
}

void displayBookInfo(const Book* book) {
    cout << "\n---------- BOOK INFORMATION ----------\n";
    cout << "Book ID: " << book->id << '\n';
    cout << "Title: " << book->title << '\n';
    cout << "Author: " << book->author << '\n';
    cout << "Status: " << (book->available ? "Available" : "Issued") << '\n';
    cout << "Issued To: " << (book->available ? "Not issued" : book->issuedTo) << '\n';
    cout << "--------------------------------------\n";
}

int countBooks() {
    if (isBookListEmpty()) {
        return 0;
    }

    int count = 0;
    Book* current = head;
    do {
        count++;
        current = current->next;
    } while (current != head);

    return count;
}

// ---------- STAFF MANAGEMENT: SINGLY LINKED LIST ----------

bool isStaffListEmpty() {
    return staffHead == nullptr;
}

Staff* findStaff(int staffID) {
    Staff* current = staffHead;
    while (current != nullptr) {
        if (current->staffID == staffID) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void displayStaffInfo(const Staff* staff) {
    cout << "\n---------- STAFF INFORMATION ----------\n";
    cout << "Staff ID: " << staff->staffID << '\n';
    cout << "Name: " << staff->name << '\n';
    cout << "Designation: " << staff->designation << '\n';
    cout << "Contact: " << staff->contact << '\n';
    cout << "---------------------------------------\n";
}

void addStaff() {
    int id = readInt("\nEnter Staff ID: ");
    if (id <= 0) {
        cout << "Staff ID must be a positive number.\n";
        return;
    }

    if (findStaff(id) != nullptr) {
        cout << "Duplicate Staff ID. A staff member with this ID already exists.\n";
        return;
    }

    string name = readNonEmptyLine("Enter Staff Name: ");
    if (name.empty()) return;
    string designation = readNonEmptyLine("Enter Designation: ");
    if (designation.empty()) return;
    string contact = readNonEmptyLine("Enter Contact Number: ");
    if (contact.empty()) return;

    Staff* newStaff = new Staff;
    newStaff->staffID = id;
    newStaff->name = name;
    newStaff->designation = designation;
    newStaff->contact = contact;
    newStaff->next = nullptr;

    if (isStaffListEmpty()) {
        staffHead = newStaff;
    } else {
        Staff* current = staffHead;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newStaff;
    }

    cout << "Staff member added successfully.\n";
}

void displayStaff() {
    if (isStaffListEmpty()) {
        cout << "\nNo staff records available.\n";
        return;
    }

    cout << "\n========== ALL STAFF RECORDS ==========\n";
    Staff* current = staffHead;
    while (current != nullptr) {
        displayStaffInfo(current);
        current = current->next;
    }
}

void searchStaff() {
    int id = readInt("\nEnter Staff ID to search: ");
    if (id <= 0) {
        cout << "Staff ID must be a positive number.\n";
        return;
    }

    Staff* staff = findStaff(id);
    if (staff == nullptr) {
        cout << "Staff member not found.\n";
        return;
    }

    cout << "\nStaff member found successfully.\n";
    displayStaffInfo(staff);
}

void updateStaff() {
    int id = readInt("\nEnter Staff ID to update: ");
    if (id <= 0) {
        cout << "Staff ID must be a positive number.\n";
        return;
    }

    Staff* staff = findStaff(id);
    if (staff == nullptr) {
        cout << "Staff member not found.\n";
        return;
    }

    cout << "Current Name: " << staff->name << '\n';
    string newName = readNonEmptyLine("Enter New Name: ");
    if (newName.empty()) return;
    cout << "Current Designation: " << staff->designation << '\n';
    string newDesignation = readNonEmptyLine("Enter New Designation: ");
    if (newDesignation.empty()) return;
    cout << "Current Contact: " << staff->contact << '\n';
    string newContact = readNonEmptyLine("Enter New Contact Number: ");
    if (newContact.empty()) return;

    staff->name = newName;
    staff->designation = newDesignation;
    staff->contact = newContact;
    cout << "Staff details updated successfully.\n";
}

void deleteStaff() {
    if (isStaffListEmpty()) {
        cout << "\nNo staff records available to delete.\n";
        return;
    }

    int id = readInt("\nEnter Staff ID to delete: ");
    if (id <= 0) {
        cout << "Staff ID must be a positive number.\n";
        return;
    }

    Staff* current = staffHead;
    Staff* previous = nullptr;

    while (current != nullptr && current->staffID != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Staff member not found.\n";
        return;
    }

    if (previous == nullptr) {
        staffHead = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;
    cout << "Staff record deleted successfully.\n";
}

void staffManagementMenu() {
    int choice;
    do {
        cout << "\n====== STAFF MANAGEMENT ======\n";
        cout << "1. Add Staff\n";
        cout << "2. Display All Staff\n";
        cout << "3. Search Staff by ID\n";
        cout << "4. Update Staff\n";
        cout << "5. Delete Staff\n";
        cout << "6. Back to Main Menu\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addStaff(); break;
            case 2: displayStaff(); break;
            case 3: searchStaff(); break;
            case 4: updateStaff(); break;
            case 5: deleteStaff(); break;
            case 6: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice. Please select 1 to 6.\n";
        }
    } while (choice != 6);
}

// ---------- STACK: ACTIVITY HISTORY ----------

void pushActivity(int bookID, const string& title,
                  const string& activityType, const string& studentName) {
    // Grow the stack array whenever it becomes full.
    if (top + 1 == activityCapacity) {
        int newCapacity = (activityCapacity == 0) ? 10 : activityCapacity * 2;
        Activity* newStack = new Activity[newCapacity];
        for (int i = 0; i <= top; i++) {
            newStack[i] = activityStack[i];
        }
        delete[] activityStack;
        activityStack = newStack;
        activityCapacity = newCapacity;
    }

    top++;
    activityStack[top].bookID = bookID;
    activityStack[top].title = title;
    activityStack[top].activityType = activityType;
    activityStack[top].studentName = studentName;
}

void displayHistory() {
    if (isActivityStackEmpty()) {
        cout << "\nNo activity history available.\n";
        return;
    }

    cout << "\n========== RECENT ACTIVITIES (LATEST FIRST) ==========\n";
    for (int i = top; i >= 0; i--) {
        cout << "\nActivity " << (top - i + 1) << '\n';
        cout << "Book ID: " << activityStack[i].bookID << '\n';
        cout << "Title: " << activityStack[i].title << '\n';
        cout << "Activity: " << activityStack[i].activityType << '\n';
        cout << "Student: " << activityStack[i].studentName << '\n';
    }
    cout << "======================================================\n";
}

void peekActivity() {
    if (isActivityStackEmpty()) {
        cout << "\nActivity history is empty. Nothing to display.\n";
        return;
    }

    cout << "\n========== LATEST ACTIVITY ==========\n";
    cout << "Book ID: " << activityStack[top].bookID << '\n';
    cout << "Title: " << activityStack[top].title << '\n';
    cout << "Activity: " << activityStack[top].activityType << '\n';
    cout << "Student: " << activityStack[top].studentName << '\n';
    cout << "=====================================\n";
}

void popActivity() {
    if (isActivityStackEmpty()) {
        cout << "\nActivity history is empty. Stack underflow.\n";
        return;
    }

    cout << "\nRemoving latest activity:\n";
    cout << "Book ID: " << activityStack[top].bookID << '\n';
    cout << "Title: " << activityStack[top].title << '\n';
    cout << "Activity: " << activityStack[top].activityType << '\n';
    cout << "Student: " << activityStack[top].studentName << '\n';
    top--;
    cout << "Latest history record removed.\n";
}

// ---------- BOOK MANAGEMENT: CIRCULAR DOUBLY LINKED LIST ----------

void addBook() {
    int id = readInt("\nEnter Book ID: ");
    if (id <= 0) {
        cout << "Book ID must be a positive number.\n";
        return;
    }

    if (findBook(id) != nullptr) {
        cout << "Duplicate Book ID. A book with this ID already exists.\n";
        return;
    }

    string title = readNonEmptyLine("Enter Book Title: ");
    if (title.empty()) return;
    string author = readNonEmptyLine("Enter Author Name: ");
    if (author.empty()) return;

    Book* newBook = new Book;
    newBook->id = id;
    newBook->title = title;
    newBook->author = author;
    newBook->available = true;
    newBook->issuedTo = "";

    if (isBookListEmpty()) {
        head = tail = newBook;
        newBook->next = newBook;
        newBook->prev = newBook;
    } else {
        newBook->prev = tail;
        newBook->next = head;
        tail->next = newBook;
        head->prev = newBook;
        tail = newBook;
    }

    cout << "Book added successfully.\n";
}

void displayBooks() {
    if (isBookListEmpty()) {
        cout << "\nNo books available.\n";
        return;
    }

    cout << "\n========== ALL BOOKS ==========\n";
    Book* current = head;
    do {
        displayBookInfo(current);
        current = current->next;
    } while (current != head);
}

void reverseDisplay() {
    if (isBookListEmpty()) {
        cout << "\nNo books available.\n";
        return;
    }

    cout << "\n====== BOOKS IN REVERSE ======\n";
    Book* current = tail;
    do {
        displayBookInfo(current);
        current = current->prev;
    } while (current != tail);
}

void updateBook() {
    if (isBookListEmpty()) {
        cout << "\nLibrary is empty. No book to update.\n";
        return;
    }

    int id = readInt("\nEnter Book ID to update: ");
    if (id <= 0) {
        cout << "Book ID must be a positive number.\n";
        return;
    }

    Book* book = findBook(id);
    if (book == nullptr) {
        cout << "Book not found.\n";
        return;
    }

    cout << "Current Title: " << book->title << '\n';
    string newTitle = readNonEmptyLine("Enter New Title: ");
    if (newTitle.empty()) return;

    cout << "Current Author: " << book->author << '\n';
    string newAuthor = readNonEmptyLine("Enter New Author: ");
    if (newAuthor.empty()) return;

    book->title = newTitle;
    book->author = newAuthor;
    cout << "Book details updated successfully.\n";
}

void deleteBook() {
    if (isBookListEmpty()) {
        cout << "\nLibrary is empty. No book to delete.\n";
        return;
    }

    int id = readInt("\nEnter Book ID to delete: ");
    if (id <= 0) {
        cout << "Book ID must be a positive number.\n";
        return;
    }

    Book* target = findBook(id);
    if (target == nullptr) {
        cout << "Book not found.\n";
        return;
    }

    if (!target->available) {
        cout << "Cannot delete this book because it is currently issued to "
             << target->issuedTo << ".\n";
        return;
    }

    if (target == head && target == tail) {
        head = tail = nullptr;
    } else if (target == head) {
        head = head->next;
        head->prev = tail;
        tail->next = head;
    } else if (target == tail) {
        tail = tail->prev;
        tail->next = head;
        head->prev = tail;
    } else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
    }

    delete target;
    cout << "Book deleted successfully.\n";
}

// ---------- SEARCH ----------

void searchByID() {
    int id = readInt("\nEnter Book ID to search: ");
    if (id <= 0) {
        cout << "Book ID must be a positive number.\n";
        return;
    }

    Book* book = findBook(id);
    if (book == nullptr) {
        cout << "Book not found.\n";
        return;
    }

    cout << "\nBook found successfully.\n";
    displayBookInfo(book);
}

void searchByTitle() {
    if (isBookListEmpty()) {
        cout << "\nLibrary is empty. No books to search.\n";
        return;
    }

    string title = readNonEmptyLine("\nEnter complete Book Title: ");
    if (title.empty()) return;

    Book* current = head;
    do {
        if (current->title == title) {
            cout << "\nBook found successfully.\n";
            displayBookInfo(current);
            return;
        }
        current = current->next;
    } while (current != head);

    cout << "Book not found.\n";
}

// ---------- AVAILABILITY CHECK ----------

void checkAvailability() {
    int id = readInt("\nEnter Book ID to check availability: ");
    if (id <= 0) {
        cout << "Book ID must be a positive number.\n";
        return;
    }

    Book* book = findBook(id);
    if (book == nullptr) {
        cout << "Book does not exist in the catalogue.\n";
        return;
    }

    displayBookInfo(book);
    if (book->available) {
        cout << "Availability Result: This book is AVAILABLE.\n";
    } else {
        cout << "Availability Result: This book is currently ISSUED to "
             << book->issuedTo << ".\n";
    }
}

// ---------- QUEUE: WAITING LIST ----------

void enqueue() {
    int id = readInt("\nEnter Book ID for waiting request: ");
    if (id <= 0) {
        cout << "Book ID must be a positive number.\n";
        return;
    }

    Book* book = findBook(id);
    if (book == nullptr) {
        cout << "Book does not exist. Waiting request not accepted.\n";
        return;
    }

    if (book->available) {
        cout << "This book is available. No waiting request is needed.\n";
        return;
    }

    string student = readNonEmptyLine("Enter Student Name: ");
    if (student.empty()) return;

    QueueNode* newNode = new QueueNode;
    newNode->bookID = id;
    newNode->studentName = student;
    newNode->next = nullptr;

    if (isQueueEmpty()) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    cout << "Waiting request added successfully.\n";
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "\nWaiting list is empty.\n";
        return;
    }

    cout << "\n========== STUDENT WAITING LIST ==========\n";
    QueueNode* current = front;
    int requestNumber = 1;

    while (current != nullptr) {
        cout << "\nRequest " << requestNumber++ << '\n';
        cout << "Book ID: " << current->bookID << '\n';
        cout << "Student Name: " << current->studentName << '\n';
        current = current->next;
    }

    cout << "\nFRONT: First request\nREAR: Last request\n";
    cout << "==========================================\n";
}

// When a book is returned, assign it to the earliest waiting request for that ID.
// Requests for other book IDs remain in their original FIFO order.
void assignToNextWaitingStudent(Book* book) {
    QueueNode* previous = nullptr;
    QueueNode* current = front;

    while (current != nullptr && current->bookID != book->id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        return;
    }

    string nextStudent = current->studentName;

    if (previous == nullptr) {
        front = current->next;
    } else {
        previous->next = current->next;
    }

    if (current == rear) {
        rear = previous;
    }

    if (front == nullptr) {
        rear = nullptr;
    }

    delete current;

    book->available = false;
    book->issuedTo = nextStudent;
    pushActivity(book->id, book->title, "ISSUED/ASSIGNED", nextStudent);

    cout << "Book automatically assigned to " << nextStudent << ".\n";
}

// ---------- ISSUE AND RETURN ----------

void issueBook() {
    int id = readInt("\nEnter Book ID to issue: ");
    if (id <= 0) {
        cout << "Book ID must be a positive number.\n";
        return;
    }

    Book* book = findBook(id);
    if (book == nullptr) {
        cout << "Book does not exist. Issue operation cancelled.\n";
        return;
    }

    if (!book->available) {
        cout << "Book is already issued to " << book->issuedTo << ".\n";
        return;
    }

    string student = readNonEmptyLine("Enter Student Name: ");
    if (student.empty()) return;

    book->available = false;
    book->issuedTo = student;
    pushActivity(book->id, book->title, "ISSUED", student);

    cout << "Book issued successfully to " << student << ".\n";
}

void returnBook() {
    int id = readInt("\nEnter Book ID to return: ");
    if (id <= 0) {
        cout << "Book ID must be a positive number.\n";
        return;
    }

    Book* book = findBook(id);
    if (book == nullptr) {
        cout << "Book does not exist. Return operation cancelled.\n";
        return;
    }

    if (book->available) {
        cout << "This book is already available. It cannot be returned again.\n";
        return;
    }

    string previousStudent = book->issuedTo;
    book->available = true;
    book->issuedTo = "";
    pushActivity(book->id, book->title, "RETURNED", previousStudent);

    cout << "Book returned successfully.\n";
    assignToNextWaitingStudent(book);

    if (book->available) {
        cout << "Book is now available in the library.\n";
    }
}

// ---------- SORTING: CORE DSA 4 ----------

void sortBooksMenu() {
    int choice;

    do {
        cout << "\n========== SORT BOOKS ==========\n";
        cout << "1. Sort by Book ID\n";
        cout << "2. Sort by Book Title\n";
        cout << "3. Back to Main Menu\n";

        choice = readInt("Enter your choice: ");

        if (choice == 1 || choice == 2) {
            int total = countBooks();

            if (total == 0) {
                cout << "\nCatalogue is empty. No books to sort.\n";
                continue;
            }

            if (total == 1) {
                cout << "\nOnly one book exists. It is already sorted.\n";
                displayBooks();
                continue;
            }

            // Temporary array contains pointers to existing catalogue nodes.
            Book** bookArray = new Book*[total];
            Book* current = head;

            for (int i = 0; i < total; i++) {
                bookArray[i] = current;
                current = current->next;
            }

            if (choice == 1) {
                // Bubble Sort by Book ID, ascending.
                for (int i = 0; i < total - 1; i++) {
                    for (int j = 0; j < total - i - 1; j++) {
                        if (bookArray[j]->id > bookArray[j + 1]->id) {
                            Book* temp = bookArray[j];
                            bookArray[j] = bookArray[j + 1];
                            bookArray[j + 1] = temp;
                        }
                    }
                }

                cout << "\n========== BOOKS SORTED BY ID (ASCENDING) ==========\n";
            } else {
                // Insertion Sort by Book Title, alphabetical ascending.
                for (int i = 1; i < total; i++) {
                    Book* key = bookArray[i];
                    int j = i - 1;

                    while (j >= 0 && bookArray[j]->title > key->title) {
                        bookArray[j + 1] = bookArray[j];
                        j--;
                    }

                    bookArray[j + 1] = key;
                }

                cout << "\n========== BOOKS SORTED BY TITLE (A-Z) ==========\n";
            }

            for (int i = 0; i < total; i++) {
                displayBookInfo(bookArray[i]);
            }

            // Delete only the temporary pointer array, never the catalogue nodes.
            delete[] bookArray;
            cout << "\nSorting completed. Original catalogue links remain unchanged.\n";
        } else if (choice == 3) {
            cout << "Returning to Main Menu...\n";
        } else {
            cout << "Invalid choice. Please select 1, 2, or 3.\n";
        }

    } while (choice != 3);
}

// ---------- SUBMENUS ----------

void bookManagementMenu() {
    int choice;
    do {
        cout << "\n====== BOOK MANAGEMENT ======\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Display Books in Reverse\n";
        cout << "4. Update Book\n";
        cout << "5. Delete Book\n";
        cout << "6. Count Books\n";
        cout << "7. Back to Main Menu\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: reverseDisplay(); break;
            case 4: updateBook(); break;
            case 5: deleteBook(); break;
            case 6: cout << "\nTotal Books: " << countBooks() << '\n'; break;
            case 7: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice. Please select 1 to 7.\n";
        }
    } while (choice != 7);
}

void searchBooksMenu() {
    int choice;
    do {
        cout << "\n========== SEARCH BOOKS ==========\n";
        cout << "1. Search by Book ID\n";
        cout << "2. Search by Book Title\n";
        cout << "3. Back to Main Menu\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: searchByID(); break;
            case 2: searchByTitle(); break;
            case 3: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice. Please select 1, 2, or 3.\n";
        }
    } while (choice != 3);
}

void activityHistoryMenu() {
    int choice;
    do {
        cout << "\n======= ACTIVITY HISTORY MENU =======\n";
        cout << "1. Display Recent Activities\n";
        cout << "2. View Latest Activity\n";
        cout << "3. Remove Latest History Record\n";
        cout << "4. Back to Main Menu\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: displayHistory(); break;
            case 2: peekActivity(); break;
            case 3: popActivity(); break;
            case 4: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice. Please select 1 to 4.\n";
        }
    } while (choice != 4);
}

void waitingListMenu() {
    int choice;
    do {
        cout << "\n======= WAITING LIST MENU =======\n";
        cout << "1. Request Unavailable Book\n";
        cout << "2. Display Waiting List\n";
        cout << "3. Back to Main Menu\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: enqueue(); break;
            case 2: displayQueue(); break;
            case 3: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice. Please select 1, 2, or 3.\n";
        }
    } while (choice != 3);
}

// ---------- MEMORY CLEANUP ----------

void cleanupMemory() {
    // Delete every catalogue node while maintaining the circular list safely.
    while (!isBookListEmpty()) {
        Book* temp = head;

        if (head == tail) {
            head = nullptr;
            tail = nullptr;
        } else {
            head = head->next;
            head->prev = tail;
            tail->next = head;
        }

        delete temp;
    }

    // Delete every dynamically allocated waiting queue node.
    while (!isQueueEmpty()) {
        QueueNode* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;

    // Release the dynamic array used by the Activity Stack.
    delete[] activityStack;
    activityStack = nullptr;
    activityCapacity = 0;
    top = -1;

    // Delete every dynamically allocated staff node.
    while (staffHead != nullptr) {
        Staff* temp = staffHead;
        staffHead = staffHead->next;
        delete temp;
    }
}

// ---------- MAIN PROGRAM ----------

int main() {
    int choice;

    do {
        cout << "\n======= LIBRARY MANAGEMENT SYSTEM =======\n";
        cout << "1. Book Management\n";
        cout << "2. Search Books\n";
        cout << "3. Sort Books\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. View Activity History\n";
        cout << "7. View Waiting List\n";
        cout << "8. Count Books\n";
        cout << "9. Check Book Availability\n";
        cout << "10. Staff Management\n";
        cout << "11. Exit\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: bookManagementMenu(); break;
            case 2: searchBooksMenu(); break;
            case 3: sortBooksMenu(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: activityHistoryMenu(); break;
            case 7: waitingListMenu(); break;
            case 8:
                cout << "\nTotal Books: " << countBooks() << '\n';
                break;
            case 9: checkAvailability(); break;
            case 10: staffManagementMenu(); break;
            case 11:
                cout << "Exiting Library Management System...\n";
                break;
            default:
                cout << "Invalid choice. Please select 1 to 11.\n";
        }
    } while (choice != 11);

    cleanupMemory();
    cout << "All dynamically allocated memory has been released.\n";
    return 0;
}
