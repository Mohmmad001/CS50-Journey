# 📱 Contact Management System

#### Video Demo:  <https://youtu.be/zpCJ0XGVlo8>

## 🖥️ Description

The **Contact Management System** is a software application developed in C, designed to help users efficiently manage their personal or professional contact information. The system features a **user-friendly, interactive interface** that leverages **color-coded feedback** to enhance the user experience and provide immediate visual cues for each action being performed.

The primary purpose of this system is to organize contact details, allowing users to easily add, delete, search, and manage contacts within various predefined categories such as **family**, **work**, and others. With the integration of a **call simulation feature**, users can not only track contact information but also simulate making calls and view detailed call history, including the total call duration, date, and time. The program ensures that data is securely stored and easily accessible, offering seamless navigation across various options.

## 🖥️ User Input and File Management

When running the program, it will first prompt the user to enter specific details based on their chosen action. If the selected feature requires working with files, the program will ask for the number of files before proceeding.

When running the program for the first time, it automatically generates four essential files:

- **files_category.txt** – Stores the list of contact categories.
- **family.txt** – A default category for storing family contacts.
- **work.txt** – A default category for storing work-related contacts.
- **call_history.txt** – Logs all call details, including:
  - Call ID
  - Name of the contact
  - Phone number
  - Date & Time of the call
  - Total call duration

Users can create, edit, delete, and search for contacts while also simulating calls and tracking call history. The system ensures organized storage and efficient retrieval of contact information.

### 🖥️ Enhanced User Experience

- **Visual Feedback System**:
  - 🟢 Green: Successful operations
  - 🔴 Red: Error notifications
  - 🔵🟡 Blue/Yellow: Informational prompts
- **Intuitive Navigation**:
  - Number-based menu selection
  - Context-sensitive guidance
- **Robust Input Handling**:
  - Buffer overflow protection
  - Type validation

---

## 🌟 Key Features:

- 🟢 **Color-coded Interface**: Feedback is color-coded to improve readability and user experience.
- 🗂️ **File-based Contact Management**: Organizes contacts into separate files like `family.txt` and `work.txt`.
- 📞 **Call Simulation**: Allows users to simulate calls and track their history.
- 🔐 **Data Security**: Uses a simple XOR encryption method to secure phone numbers.
- 📊 **Call History Analysis**: Provides call duration analysis with customizable time frames.
- 🔍 **Contact Search**: Quickly search for contacts by name with case-insensitive matching.

---

### 📌 Design Choices

The **Contact Management System** is designed using multiple functions to improve readability, maintainability, and future scalability. Each function handles a specific task, making the code modular and easier to debug or expand.

---

### 🔧 Functional Breakdown

**Core Program Functions**

1. **int display_main_menu(void)** → Displays the main menu for user navigation.

---

    ```
    ========================================
    Contact Management System
    ========================================
    1. Display contacts
    2. Add a new contact
    3. Delete a contact
    4. Search for a contact
    5. Make a call
    6. Flip names
    7. Call duration analysis
    8. View call history
    9. View saved files
    10. Add a new file
    11. Exit
    ========================================
    ```

2. **int load_file_records(void)** → Loads the list of available contact files from `files_category.txt`.
3. **void cleanup_file_records(void)** → Frees allocated memory for file records.
4. **void initialize_default_files(void)** → Ensures the required files (`files_category.txt`, `family.txt`, `work.txt`, `call_history.txt`) exist.

**Contact Management Functions**:
- **display_contacts(void)**: Displays all contacts stored in a selected file.
- **add_contact(ContactEntry user_input)**: Adds a new contact to a selected file.
- **delete_contact(ContactEntry user_input)**: Deletes a contact from a selected file.
- **search_contact(ContactEntry user_input)**: Searches for a contact within a selected file.

---

**Call Handling Functions**:

- **int make_call(ContactEntry user_input)**: Simulates making a call and records it in `call_history.txt`.
- **int flip_contact_names(void)**: Displays contact names in reverse order for fun.
- **void call_duration_analysis(void)**: Analyzes call durations using a matrix-based evaluation system.
- **void view_call_history(void)**: Displays a complete log of all calls made.

---

### 📂 File Management Functions:

- **int add_files(void)**: Allows users to create new contact storage files.
- **int view_files(void)**: Displays all available contact files from `files_category.txt`.

---

### 🔐 Security & Encryption:

**void encrypt(char number[], char KEY)**: Implements a simple XOR encryption for phone numbers. **Note**: If the user opens the files manually, the phone numbers will appear encrypted. **However**, when viewing the contacts through the program (using the display_contacts feature), the phone numbers will be **decrypted** and shown in a readable format.

---

### 💡 AI Assistance & Acknowledgment

This project was developed independently by **Mohamed Sharif Mohamed Rashidi Nasser**, with **AI assistance** for code review, optimization suggestions, and documentation improvements. All design decisions, coding implementations, and structural choices reflect my own work and understanding. The AI was used as a tool to refine and improve aspects such as:

- Error handling for better system stability.
- Input validation to enhance security and prevent crashes.
- Memory management to optimize performance.
- Code readability and documentation improvements for future maintainability.

---

### 📜 Future Enhancements

Some possible improvements for future versions:

- 📂 **Import/Export Contacts**: Allow users to import/export contacts in CSV format.
- 📲 **SMS Integration**: Simulate sending messages to contacts.
- 🔒 **Stronger Encryption**: Upgrade from XOR to AES or RSA encryption for better security.
- 📊 **Advanced Analytics**: More in-depth statistics on call patterns and frequency.

---

## ⚙️ Installation & Setup

1. **Compile the program**:

    ```bash
    gcc -o contact_manager contact_manager.c
    ```

2. **Run the program**:

    ```bash
    ./contact_manager
    ```

Ensure that you have the required C compiler (like `gcc`) installed on your machine.

---


