#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int MAX = 100;

struct Book {
    int id;
    string title;
    string author;
    bool available;
    string issuedTo;
    Book* next;
    Book* prev;
};

struct Activity {
    int bookID;
    string title;
    string activityType;
    string studentName;
};

struct QueueNode {
    int bookID;
    string studentName;
    QueueNode* next;
};

Book* head = nullptr;
Book* tail = nullptr;

Activity activityStack[MAX];
int top = -1;

QueueNode* front = nullptr;
QueueNode* rear = nullptr;

bool isBookListEmpty() {
    return head == nullptr;
}

bool isEmpty() {
    return top == -1;
}

bool isFull() {
    return top == MAX - 1;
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

void displayBookInfo(Book* book) {
    cout << "\n---------- BOOK INFORMATION ----------\n";
    cout << "Book ID: " << book->id << '\n';
    cout << "Title: " << book->title << '\n';
    cout << "Author: " << book->author << '\n';
    cout << "Status: " << (book->available ? "Available" : "Issued") << '\n';

    if (!book->available) {
        cout << "Issued To: " << book->issuedTo << '\n';
    } else {
        cout << "Issued To: Not issued\n";
    }

    cout << "--------------------------------------\n";
}

void pushActivity(int bookID, string title, string activityType, string studentName) {
    if (isFull()) {
        cout << "Activity history is full. This activity was not recorded.\n";
        return;
    }

    top++;
    activityStack[top].bookID = bookID;
    activityStack[top].title = title;
    activityStack[top].activityType = activityType;
    activityStack[top].studentName = studentName;

    cout << "Activity recorded in history.\n";
}

void popActivity() {
    if (isEmpty()) {
        cout << "\nActivity history is empty. Stack underflow.\n";
        return;
    }

    cout << "\nRemoving latest activity:\n";
    cout << "Book ID: " << activityStack[top].bookID << '\n';
    cout << "Title: " << activityStack[top].title << '\n';
    cout << "Activity: " << activityStack[top].activityType << '\n';
    cout << "Student: " << activityStack[top].studentName << '\n';

    top--;
    cout << "Latest activity removed from history.\n";
}

void peekActivity() {
    if (isEmpty()) {
        cout << "\nActivity history is empty. Nothing to peek.\n";
        return;
    }

    cout << "\n========== LATEST ACTIVITY ==========\n";
    cout << "Book ID: " << activityStack[top].bookID << '\n';
    cout << "Title: " << activityStack[top].title << '\n';
    cout << "Activity: " << activityStack[top].activityType << '\n';
    cout << "Student: " << activityStack[top].studentName << '\n';
    cout << "=====================================\n";
}

void displayHistory() {
    if (isEmpty()) {
        cout << "\nNo activity history available.\n";
        return;
    }

    cout << "\n========== ACTIVITY HISTORY ==========\n";

    for (int i = top; i >= 0; i--) {
        cout << "\nActivity " << (top - i + 1) << '\n';
        cout << "Book ID: " << activityStack[i].bookID << '\n';
        cout << "Title: " << activityStack[i].title << '\n';
        cout << "Activity: " << activityStack[i].activityType << '\n';
        cout << "Student: " << activityStack[i].studentName << '\n';
    }

    cout << "======================================\n";
}

void addBook() {
    int id;
    cout << "\nEnter Book ID: ";
    cin >> id;

    if (findBook(id) != nullptr) {
        cout << "A book with this ID already exists.\n";
        return;
    }

    Book* newBook = new Book;
    newBook->id = id;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Book Title: ";
    getline(cin, newBook->title);

    cout << "Enter Author Name: ";
    getline(cin, newBook->author);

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

    Book* current = head;
    cout << "\n========== ALL BOOKS ==========\n";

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

    Book* current = tail;
    cout << "\n====== BOOKS IN REVERSE ======\n";

    do {
        displayBookInfo(current);
        current = current->prev;
    } while (current != tail);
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

void updateBook() {
    if (isBookListEmpty()) {
        cout << "\nLibrary is empty. No book to update.\n";
        return;
    }

    int id;
    cout << "\nEnter Book ID to update: ";
    cin >> id;

    Book* current = findBook(id);

    if (current == nullptr) {
        cout << "Book not found.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Current Title: " << current->title << '\n';
    cout << "Enter New Title: ";
    getline(cin, current->title);

    cout << "Current Author: " << current->author << '\n';
    cout << "Enter New Author: ";
    getline(cin, current->author);

    cout << "Book details updated successfully.\n";
}

void deleteBook() {
    if (isBookListEmpty()) {
        cout << "\nLibrary is empty. No book to delete.\n";
        return;
    }

    int id;
    cout << "\nEnter Book ID to delete: ";
    cin >> id;

    Book* target = findBook(id);

    if (target == nullptr) {
        cout << "Book not found.\n";
        return;
    }

    if (!target->available) {
        cout << "Cannot delete this book. It is currently issued to "
             << target->issuedTo << ".\n";
        return;
    }

    if (target == head && target == tail) {
        head = nullptr;
        tail = nullptr;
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

void searchByID() {
    if (isBookListEmpty()) {
        cout << "\nLibrary is empty. No books to search.\n";
        return;
    }

    int id;
    cout << "\nEnter Book ID to search: ";
    cin >> id;

    Book* current = head;

    do {
        if (current->id == id) {
            cout << "\nBook found successfully.\n";
            displayBookInfo(current);
            return;
        }

        current = current->next;
    } while (current != head);

    cout << "Book Not Found.\n";
}

void searchByTitle() {
    if (isBookListEmpty()) {
        cout << "\nLibrary is empty. No books to search.\n";
        return;
    }

    string searchTitle;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\nEnter complete Book Title: ";
    getline(cin, searchTitle);

    Book* current = head;

    do {
        if (current->title == searchTitle) {
            cout << "\nBook found successfully.\n";
            displayBookInfo(current);
            return;
        }

        current = current->next;
    } while (current != head);

    cout << "Book Not Found.\n";
}

void issueBook() {
    if (isBookListEmpty()) {
        cout << "\nLibrary is empty. No book to issue.\n";
        return;
    }

    int id;
    cout << "\nEnter Book ID to issue: ";
    cin >> id;

    Book* book = findBook(id);

    if (book == nullptr) {
        cout << "Book Not Found.\n";
        return;
    }

    if (!book->available) {
        cout << "Book Already Issued.\n";
        cout << "Issued To: " << book->issuedTo << '\n';
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Student Name: ";
    getline(cin, book->issuedTo);

    book->available = false;

    pushActivity(book->id, book->title, "ISSUED", book->issuedTo);

    cout << "Book issued successfully to " << book->issuedTo << ".\n";
}

void returnBook() {
    if (isBookListEmpty()) {
        cout << "\nLibrary is empty. No book to return.\n";
        return;
    }

    int id;
    cout << "\nEnter Book ID to return: ";
    cin >> id;

    Book* book = findBook(id);

    if (book == nullptr) {
        cout << "Book Not Found.\n";
        return;
    }

    if (book->available) {
        cout << "Book Is Already Available.\n";
        return;
    }

    string previousStudent = book->issuedTo;
    book->available = true;
    book->issuedTo = "";

    pushActivity(book->id, book->title, "RETURNED", previousStudent);

    QueueNode* previous = nullptr;
    QueueNode* current = front;

    while (current != nullptr && current->bookID != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Book Returned Successfully.\n";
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

    cout << "Book has been automatically assigned to " << nextStudent << ".\n";
}

void enqueue() {
    int id;
    cout << "\nEnter Book ID for waiting request: ";
    cin >> id;

    Book* book = findBook(id);

    if (book == nullptr) {
        cout << "Book Not Found. Waiting request not accepted.\n";
        return;
    }

    if (book->available) {
        cout << "This book is currently available. No waiting request needed.\n";
        return;
    }

    QueueNode* newNode = new QueueNode;
    newNode->bookID = id;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Student Name: ";
    getline(cin, newNode->studentName);

    newNode->next = nullptr;

    if (isQueueEmpty()) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    cout << "Waiting request added successfully.\n";
}

void dequeue() {
    if (isQueueEmpty()) {
        cout << "\nWaiting list is empty. No request to remove.\n";
        return;
    }

    QueueNode* temp = front;

    cout << "\nRemoving first waiting request:\n";
    cout << "Book ID: " << temp->bookID << '\n';
    cout << "Student Name: " << temp->studentName << '\n';

    front = front->next;

    if (front == nullptr) {
        rear = nullptr;
    }

    delete temp;
    cout << "First waiting request removed successfully.\n";
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "\nWaiting list is empty.\n";
        return;
    }

    QueueNode* current = front;
    int requestNumber = 1;

    cout << "\n========== STUDENT WAITING LIST ==========\n";

    while (current != nullptr) {
        cout << "\nRequest " << requestNumber << '\n';
        cout << "Book ID: " << current->bookID << '\n';
        cout << "Student Name: " << current->studentName << '\n';

        current = current->next;
        requestNumber++;
    }

    cout << "\nFRONT: First request shown above\n";
    cout << "REAR: Last request shown above\n";
    cout << "==========================================\n";
}

void waitingListMenu() {
    int choice;

    do {
        cout << "\n======= WAITING LIST MENU =======\n";
        cout << "1. View Waiting List\n";
        cout << "2. Remove First Waiting Request\n";
        cout << "3. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayQueue();
                break;

            case 2:
                dequeue();
                break;

            case 3:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);
}

void activityHistoryMenu() {
    int choice;

    do {
        cout << "\n======= ACTIVITY HISTORY MENU =======\n";
        cout << "1. Display All Activity History\n";
        cout << "2. Peek Latest Activity\n";
        cout << "3. Pop Latest Activity\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayHistory();
                break;

            case 2:
                peekActivity();
                break;

            case 3:
                popActivity();
                break;

            case 4:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 4);
}

void searchBooksMenu() {
    int choice;

    do {
        cout << "\n========== SEARCH BOOKS ==========\n";
        cout << "1. Search by Book ID\n";
        cout << "2. Search by Book Title\n";
        cout << "3. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                searchByID();
                break;

            case 2:
                searchByTitle();
                break;

            case 3:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);
}

void bookManagementMenu() {
    int choice;

    do {
        cout << "\n====== BOOK MANAGEMENT ======\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Display Books in Reverse\n";
        cout << "4. Update Book\n";
        cout << "5. Delete Book\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                reverseDisplay();
                break;

            case 4:
                updateBook();
                break;

            case 5:
                deleteBook();
                break;

            case 6:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);
}


void sortBooksMenu() {
    int choice;

    do {
        cout << "\n========== SORT BOOKS ==========" << endl;
        cout << "1. Sort by Book ID" << endl;
        cout << "2. Sort by Book Title" << endl;
        cout << "3. Back to Main Menu" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int total = countBooks();

                if (total == 0) {
                    cout << "\nCatalogue is empty. No books to sort.\n";
                    break;
                }

                if (total == 1) {
                    cout << "\nOnly one book exists. It is already sorted.\n";
                    displayBooks();
                    break;
                }

                // Temporary array stores addresses of existing Book nodes.
                Book** bookArray = new Book*[total];

                Book* current = head;
                for (int i = 0; i < total; i++) {
                    bookArray[i] = current;
                    current = current->next;
                }

                // Bubble Sort by Book ID (ascending order).
                for (int i = 0; i < total - 1; i++) {
                    for (int j = 0; j < total - i - 1; j++) {
                        if (bookArray[j]->id > bookArray[j + 1]->id) {
                            Book* temp = bookArray[j];
                            bookArray[j] = bookArray[j + 1];
                            bookArray[j + 1] = temp;
                        }
                    }
                }

                cout << "\n========== BOOKS SORTED BY ID (ASCENDING) ==========" << endl;
                for (int i = 0; i < total; i++) {
                    displayBookInfo(bookArray[i]);
                }

                delete[] bookArray;
                cout << "\nSorting completed. Main catalogue remains unchanged.\n";
                break;
            }

            case 2: {
                int total = countBooks();

                if (total == 0) {
                    cout << "\nCatalogue is empty. No books to sort.\n";
                    break;
                }

                if (total == 1) {
                    cout << "\nOnly one book exists. It is already sorted.\n";
                    displayBooks();
                    break;
                }

                // Temporary array stores addresses of existing Book nodes.
                Book** bookArray = new Book*[total];

                // Copy the node addresses from the circular doubly linked list.
                Book* current = head;
                for (int i = 0; i < total; i++) {
                    bookArray[i] = current;
                    current = current->next;
                }

                // Insertion Sort by Book Title (alphabetical ascending order).
                for (int i = 1; i < total; i++) {
                    Book* key = bookArray[i];
                    int j = i - 1;

                    // Shift titles alphabetically larger than the key to the right.
                    while (j >= 0 && bookArray[j]->title > key->title) {
                        bookArray[j + 1] = bookArray[j];
                        j--;
                    }

                    // Insert the key pointer into its correct position.
                    bookArray[j + 1] = key;
                }

                cout << "\n========== BOOKS SORTED BY TITLE (A-Z) ==========" << endl;
                for (int i = 0; i < total; i++) {
                    displayBookInfo(bookArray[i]);
                }

                // Free the temporary pointer array only. Original Book nodes stay intact.
                delete[] bookArray;
                cout << "\nSorting completed. Main catalogue remains unchanged.\n";
                break;
            }

            case 3:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);
}

int main() {
    int choice;

    do {
        cout << "\n======= LIBRARY MANAGEMENT SYSTEM =======\n";
        cout << "1. Book Management\n";
        cout << "2. Search Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Count Books\n";
        cout << "6. View Activity History\n";
        cout << "7. Request Unavailable Book\n";
        cout << "8. View Waiting List\n";
        cout << "9. Sort Books\n";
        cout << "10. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                bookManagementMenu();
                break;

            case 2:
                searchBooksMenu();
                break;

            case 3:
                issueBook();
                break;

            case 4:
                returnBook();
                break;

            case 5:
                cout << "\nTotal Books: " << countBooks() << '\n';
                break;

            case 6:
                activityHistoryMenu();
                break;

            case 7:
                enqueue();
                break;

            case 8:
                waitingListMenu();
                break;

            case 9:
                sortBooksMenu();
                break;

            case 10:
                cout << "Exiting Library Management System...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 10);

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

    while (!isQueueEmpty()) {
        QueueNode* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;

    return 0;
}
