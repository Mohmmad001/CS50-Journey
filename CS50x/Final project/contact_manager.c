#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
// AI-assisted notes:
// 1. Color definitions for improved console output readability
// 2. Consistent error handling and memory management
// 3. Input validation to prevent buffer overflows
// 4. Improved variable naming for clarity
// 5. Better documentation for functions
// 6. Consistent return status codes

// Color definitions for terminal output
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
// Maximum number of contact files and input lengths
#define MAX_FILES 10
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

#define SUCCESS 0
#define ERROR -1

#define ENCRYPTION_KEY 'S'

FILE *file_pointer;
FILE *temp_file_pointer; 


typedef struct {
    char *contact_name;    
    char *contact_number;   
} ContactEntry;

typedef struct {
    int file_id;           
    char *file_name;        
} FileRecord;

// Global variables
FileRecord stored_file_records[MAX_FILES];  
int total_file_count = 0; 

// Function prototypes w
int display_main_menu(void);
int load_file_records(void);
void cleanup_file_records(void);
void initialize_default_files(void);
void display_contacts(void);
void add_contact(ContactEntry user_input);
int delete_contact(ContactEntry user_input);
int search_contact(ContactEntry user_input);
int make_call(ContactEntry user_input);
int flip_contact_names(void);
void call_duration_analysis(void); 
void view_call_history(void);
int add_files(void);
int view_files(void);
void encrypt(char number[], char KEY);

/**
 * Main function - Program entry point
 * Initializes system and handles menu operations
 */
int main()
{
    int user_choice;
    initialize_default_files();
    
    do 
    {
        user_choice = display_main_menu();
        ContactEntry user_input;
        user_input.contact_name = malloc(MAX_NAME_LENGTH * sizeof(char));
        user_input.contact_number = malloc(MAX_PHONE_LENGTH * sizeof(char));

        switch (user_choice)
        {
            case 1:
                display_contacts();          
                break;

            case 2:
                printf(GREEN "\n[+] Please enter the contact name and number: " RESET);
                scanf("%49s %14s", user_input.contact_name, user_input.contact_number);
                add_contact(user_input);
                break;

            case 3:
                printf("Enter the name of the contact you want to delete: ");
                scanf("%49s", user_input.contact_name);
                delete_contact(user_input);
                break;

            case 4:
                printf("Enter the name of the contact you want to search: ");
                scanf("%49s", user_input.contact_name);
                search_contact(user_input);
                break;

            case 5:
                printf("Enter the name of the contact and the phone: ");
                scanf("%49s %14s", user_input.contact_name, user_input.contact_number);
                make_call(user_input);
                break;

            case 6:
                flip_contact_names();
                break;

            case 7:
                call_duration_analysis(); // Updated function call
                break;

            case 8:
                view_call_history();
                break;

            case 9:
                view_files();
                break;

            case 10:
                add_files();
                break;

            case 11:
                printf(RED "\n[!] Exiting program...\n" RESET);
                break;
            
            default:
                printf(RED "\n[!] Invalid choice. Please try again.\n" RESET);
        }
        
        // Free allocated memory for contact information
        free(user_input.contact_name);
        free(user_input.contact_number);
        
    } while (user_choice != 11);

    return SUCCESS;
}

/**
 * Displays the main menu and gets user choice
 * @return int - The user's menu selection
 */
int display_main_menu(void)
{
    printf(CYAN "\n========================================\n" RESET);
    printf(BLUE "      Contact Management System\n" RESET);
    printf(CYAN "========================================\n\n" RESET);
    printf(GREEN "1." RESET " Display contacts\n");
    printf(GREEN "2." RESET " Add a new contact\n");
    printf(GREEN "3." RESET " Delete a contact\n");
    printf(GREEN "4." RESET " Search for a contact\n");
    printf(GREEN "5." RESET " Make a call\n");
    printf(GREEN "6." RESET " Flip names\n");
    printf(GREEN "7." RESET " Call duration analysis\n");  
    printf(GREEN "8." RESET " View call history\n");
    printf(GREEN "9." RESET " View saved files\n");
    printf(GREEN "10." RESET " Add a new file\n");
    printf(GREEN "11." RESET " Exit\n");
    printf(CYAN "========================================\n" RESET);
    printf(YELLOW "\nPlease enter your choice: " RESET);
    
    int choice;
   // Check if scanf reads a number; if not, or out of range, return -1
   if (scanf("%d", &choice) != 1 || choice < 1 || choice > 11) {
    while (getchar() != '\n'); // Clear input buffer
    choice = -1;               // Set invalid flag
}

return choice;
}

/**
 * Displays all contacts from a selected file
 */
void display_contacts(void)
{
    int user_choice, id;
    printf(CYAN "\n[?] Which file do you want to see the contacts from?\n" RESET);
    load_file_records();
    printf(YELLOW "\nEnter your choice: " RESET);
    scanf("%d", &user_choice);
    
    // Validate user input
    if (user_choice < 0 || user_choice-1 > total_file_count) {
        printf(RED "[!] Invalid file choice.\n" RESET);
        return;
    }
    
    // Prepare file name with proper memory allocation
    char *name = malloc(strlen(stored_file_records[user_choice-1].file_name) + 5);
    if (!name) {
        printf(RED "[!] Memory allocation failed.\n" RESET);
        return;
    }
    sprintf(name, "%s.txt", stored_file_records[user_choice-1].file_name);
    
    file_pointer = fopen(name, "r");
    if (!file_pointer) {
        printf(RED "\n[!] Error opening file.\n" RESET);
        free(name);
        return;
    }

    char *contact_name = malloc(MAX_NAME_LENGTH);
    if (!contact_name) {
        printf(RED "[!] Memory allocation failed.\n" RESET);
        fclose(file_pointer);
        free(name);
        return;
    }
    
    char phone[MAX_PHONE_LENGTH];   
    printf(BLUE "\n--- Contact List ---\n" RESET);
    while (fscanf(file_pointer, "%d %49s %14s", &id, contact_name, phone) == 3)
    { 
        encrypt(phone,ENCRYPTION_KEY);
        printf(YELLOW "%d %s %s\n" RESET, id, contact_name, phone );
    }

    fclose(file_pointer);
    free(name);
    free(contact_name);
    cleanup_file_records();
}

/**
 * Adds a new contact to a selected file
 * @param user_input - The contact information to add
 */
void add_contact(ContactEntry user_input)
{
    int file_choice, num_files, last_id = 0;

    num_files = load_file_records();

    printf("\n\nPlease Choose which file to save the contact: ");
    scanf("%d", &file_choice);

    if (file_choice < 1 || file_choice - 1 > num_files) {
        printf(RED "[!] Invalid file selection.\n" RESET);
        cleanup_file_records();
        return;
    }

    char file_name[MAX_NAME_LENGTH];
    sprintf(file_name, "%s.txt", stored_file_records[file_choice - 1].file_name);

    file_pointer = fopen(file_name, "r");
    if (!file_pointer) {
        printf(RED "[!] Error opening file.\n" RESET);
        cleanup_file_records();
        return;
    }

    // Find the last ID in the file
    char temp_name[MAX_NAME_LENGTH];
    char temp_phone[MAX_PHONE_LENGTH];

    while(fscanf(file_pointer,"%d %s %s" , &last_id, temp_name, temp_phone) != EOF)
    {    
        // Just reading to get the last ID
    }
    fclose(file_pointer);

    // Append the new contact
    file_pointer = fopen(file_name, "a");
    if (!file_pointer) {
        printf(RED "[!] Error opening file for writing.\n" RESET);
        cleanup_file_records();
        return;
    }

    strcpy(temp_phone , user_input.contact_number);
    encrypt(temp_phone , ENCRYPTION_KEY);

    fprintf(file_pointer, "%d %s %s\n", last_id + 1, user_input.contact_name, temp_phone);
    fclose(file_pointer);
    
    printf(GREEN "[✔] Contact added: %s, %s\n" RESET, user_input.contact_name, user_input.contact_number);
    cleanup_file_records();
}

/**
 * Deletes a contact from a selected file
 * @param user_input - Contact information with name to delete
 * @return int - Status code (1 for success, 0 for not found, -1 for error)
 */
int delete_contact(ContactEntry user_input)
{
    int file_choice, num_files, last_id = 0;

    num_files = load_file_records();

    printf("\n\nPlease Choose which file to delete the contact from: ");
    scanf("%d", &file_choice);

    if (file_choice < 1 || file_choice - 1 > num_files) {
        printf(RED "[!] Invalid file selection.\n" RESET);
        cleanup_file_records();
        return ERROR;
    }

    char file_name[MAX_NAME_LENGTH];
    sprintf(file_name, "%s.txt", stored_file_records[file_choice - 1].file_name);

    file_pointer = fopen(file_name, "r");
    if (!file_pointer) {
        printf(RED "[!] Error opening file.\n" RESET);
        cleanup_file_records();
        return ERROR;
    }

    char temp_name[MAX_NAME_LENGTH];
    char temp_phone[MAX_PHONE_LENGTH];
    int i = 1, found = 0;

    temp_file_pointer = fopen("temp.txt", "w");
    if (!temp_file_pointer) {
        printf(RED "[!] Error creating temporary file.\n" RESET);
        fclose(file_pointer);
        cleanup_file_records();
        return ERROR;
    }

    while(fscanf(file_pointer, "%d %s %s", &last_id, temp_name, temp_phone) != EOF)
    {    
        if(strcmp(temp_name, user_input.contact_name) == 0)
        {
            found = 1;
            continue;
        }
        fprintf(temp_file_pointer, "%d %s %s\n", i, temp_name, temp_phone);
        i++;
    }
    fclose(file_pointer);
    fclose(temp_file_pointer);

    // Replace original file with updated version
    if (remove(file_name) != 0) {
        printf(RED "[!] Error removing original file.\n" RESET);
        cleanup_file_records();
        return ERROR;
    }
    
    if (rename("temp.txt", file_name) != 0) {
        printf(RED "[!] Error renaming temporary file.\n" RESET);
        cleanup_file_records();
        return ERROR;
    }

    if(found)
    {
        printf(GREEN "[✔] Contact deleted successfully.\n" RESET);
        cleanup_file_records();
        return 1;   
    }

    printf(RED "[!] Contact was not found, no changes made.\n" RESET); 
    cleanup_file_records();
    return 0;
}

/**
 * Searches for a contact in a selected file
 * @param user_input - Contact information with name to search
 * @return int - Status code (0 for found, 1 for not found, -1 for error)
 */
int search_contact(ContactEntry user_input)
{
    int file_choice, num_files, last_id = 0;

    num_files = load_file_records();

    printf("\n\nPlease Choose which file to search the contact from: ");
    scanf("%d", &file_choice);

    if (file_choice < 1 || file_choice - 1 > num_files) {
        printf(RED "[!] Invalid file selection.\n" RESET);
        cleanup_file_records();
        return ERROR;
    }

    char file_name[MAX_NAME_LENGTH]; // Changed from MAX_FILES to MAX_NAME_LENGTH for consistency
    sprintf(file_name, "%s.txt", stored_file_records[file_choice - 1].file_name);

    file_pointer = fopen(file_name, "r");
    if (!file_pointer) {
        printf(RED "[!] Error opening file.\n" RESET);
        cleanup_file_records();
        return ERROR;
    }

    char temp_name[MAX_NAME_LENGTH];
    char temp_phone[MAX_PHONE_LENGTH];

    while(fscanf(file_pointer, "%d %s %s", &last_id, temp_name, temp_phone) != EOF)
    {    
        if(strcmp(temp_name, user_input.contact_name) == 0)
        {
            encrypt(temp_phone, ENCRYPTION_KEY);
            printf(GREEN "[✔] Contact found:\n" RESET);
            printf("ID: %d\nName: %s\nPhone: %s\n", last_id, temp_name, temp_phone);
            fclose(file_pointer);
            cleanup_file_records();
            return SUCCESS;
        }
    }
    fclose(file_pointer);

    printf(RED "[!] Contact was not found. Please check the name or file.\n" RESET); 
    cleanup_file_records();
    return 1;  
}

/**
 * Simulates making a call and records it in call history
 * @param user_input - Contact information for the call
 * @return int - Status code (0 for success, non-zero for error)
 */

 int make_call(ContactEntry user_input) 
 {
     printf(YELLOW "[☎] Calling %s (%s)...\n" RESET, user_input.contact_name, user_input.contact_number);
     
     time_t start_time = time(NULL); 
     struct tm *start_tm = localtime(&start_time);
     
     int id = 0;  // Default to 0 if no history exists
     char temp_name[MAX_NAME_LENGTH];
     char temp_phone[MAX_PHONE_LENGTH];
     double temp_duration;
 
     // Read the call history file to find the last id
     FILE *call_history_file = fopen("call_history.txt", "r");
     if (call_history_file) {
         // Improved reading logic
         while (fscanf(call_history_file, "%d %49s %14s %*d-%*d-%*d %*d:%*d %lf", 
                      &id, temp_name, temp_phone, &temp_duration) == 4) {
             // Just advancing to last record
         }
         fclose(call_history_file);
     }
     else {
         // If file doesn't exist, start with ID 0
         id = 0;
     }
 
     printf("Press Enter to end the call...\n");
     getchar();  // Consume newline
     getchar();  // Wait for Enter key press
 
     time_t end_time = time(NULL);
     double total_duration = difftime(end_time, start_time);
     
     // Append the new call to the history file
     call_history_file = fopen("call_history.txt", "a");
     if (!call_history_file) {
         printf(RED "[!] Error opening call history file for appending.\n" RESET);
         return ERROR;
     }
 
     // Get current time again in case call lasted past midnight
     time_t now = time(NULL);
     struct tm *timeinfo = localtime(&now);
     
     fprintf(call_history_file, "%d %s %s %04d-%02d-%02d %02d:%02d %.2f\n", 
             id + 1, 
             user_input.contact_name, 
             user_input.contact_number,
             timeinfo->tm_year + 1900,
             timeinfo->tm_mon + 1,
             timeinfo->tm_mday,
             timeinfo->tm_hour,
             timeinfo->tm_min,
             total_duration);
             
     fclose(call_history_file);
 
     printf(GREEN "[✔] Call completed. Assigned ID: %d\n" RESET, id + 1);
     return SUCCESS;
 }

/**
 * Displays the complete call history
 */
void view_call_history(void)
{
    int id;
    char temp_name[MAX_NAME_LENGTH];
    char temp_phone[MAX_PHONE_LENGTH];
    int year, month, day, hour, minute;
    double duration;

    FILE *call_history_file = fopen("call_history.txt", "r");
    if (!call_history_file) {
        printf(RED "[!] Error: Unable to open call history file.\n" RESET);
        return;
    }

    printf(BLUE "\n--- Call History ---\n" RESET);
    printf("ID | Name | Phone | Date | Time | Duration\n");
    printf("--------------------------------------------------------\n");

    // Read file line by line
    while (fscanf(call_history_file, "%d %49s %14s %d-%d-%d %d:%d %lf", 
                  &id, temp_name, temp_phone, 
                  &year, &month, &day, &hour, &minute, &duration) == 9) 
    {
        // Print the record details
        printf("%d | %s | %s | %04d-%02d-%02d | %02d:%02d | %.2f mins\n",
               id, temp_name, temp_phone, year, month, day, hour, minute, duration);
    }

    fclose(call_history_file);
}

/**
 * Displays contact names in reverse order
 * @return int - Status code (0 for success, -1 for error)
 */
int flip_contact_names(void)
{
    int file_choice, num_files = load_file_records();

    printf("\n\n" CYAN "[?] Please Choose which file you want to flip the contacts from: " RESET);
    scanf("%d", &file_choice);

    if (file_choice < 1 || file_choice - 1 > num_files) {
        printf(RED "[!] Invalid file selection.\n" RESET);
        cleanup_file_records();
        return ERROR;
    }

    char file_name[MAX_NAME_LENGTH];
    sprintf(file_name, "%s.txt", stored_file_records[file_choice - 1].file_name);

    file_pointer = fopen(file_name, "r");
    if (!file_pointer) {
        printf(RED "[!] Error opening file.\n" RESET);
        cleanup_file_records();
        return ERROR;
    }

    int id;
    char temp_name[MAX_NAME_LENGTH];
    char temp_phone[MAX_PHONE_LENGTH];

    printf(GREEN "\n[✔] Flipped Contact Names:\n" RESET);

    while (fscanf(file_pointer, "%d %s %s", &id, temp_name, temp_phone) != EOF)
    {
        printf(YELLOW "[%d] " RESET, id);
        printf(MAGENTA);

        for (int i = strlen(temp_name) - 1; i >= 0; i--) {
            printf("%c", temp_name[i]);
        }

        printf(RESET "\n");
    }

    fclose(file_pointer);
    cleanup_file_records(); 
    return SUCCESS;
}

/**
 * Analyzes call duration from user-input matrix
 * Renamed from call_history to avoid confusion with actual call history
 */
void call_duration_analysis(void)
{
    int call_duration_matrix[3][3]; // Renamed for clarity

    printf(CYAN "\n--- Call Duration Analysis ---\n" RESET);
    printf("Please enter a 3x3 matrix of call durations:\n");

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            printf("Enter duration for position [%d][%d]: ", i, j);
            scanf("%d", &call_duration_matrix[i][j]);
        }
    }

    printf(BLUE "\n--- Analysis Results ---\n" RESET);
    for(int i = 0; i < 3; i++)
    {
        int total_duration = 0;
        int max_duration = 0;
        for(int j = 0; j < 3; j++)
        {
            total_duration += call_duration_matrix[i][j];

            if(max_duration < call_duration_matrix[i][j])
            {
                max_duration = call_duration_matrix[i][j];
            }   
        }

        printf("Row %d - Total duration: %d minutes\n", i+1, total_duration);
        printf("Row %d - Maximum duration: %d minutes\n", i+1, max_duration);
        printf("\n");
    }
}

/**
 * Displays available files from files_category.txt
 * @return int - The highest file ID found
 */
int view_files(void)
{
    int id;
    char name[MAX_NAME_LENGTH];
    printf(BLUE "\n--- Stored Files ---\n" RESET);
    file_pointer = fopen("files_category.txt", "r");

    if (!file_pointer)
    {
        printf(RED "[!] Error opening file.\n" RESET);
        return 0;
    }

    while (fscanf(file_pointer, "%d %s", &id, name) != EOF)
    {
        printf(GREEN "%d." RESET " %s\n", id, name);
    }
    printf("\n");

    fclose(file_pointer);
    return id;
}

/**
 * Adds a new file to the system
 * @return int - Status code (1 for success, 0 for error)
 */
int add_files(void)
{
    char file_txt_name[26];  // Increased size to prevent overflow
    char file_name[22];      
    int id = view_files() + 1;

    printf(YELLOW "\n[+] Please enter the name of the new file: " RESET);
    scanf("%18s", file_name); // Limit input to avoid buffer overflow

    snprintf(file_txt_name, sizeof(file_txt_name), "%s.txt", file_name); // Safe concatenation

    file_pointer = fopen("files_category.txt", "a");
    if (!file_pointer) {
        printf(RED "[!] Error opening files_category.txt\n" RESET);
        return 0;
    }
    fprintf(file_pointer, "%d %s\n", id, file_name);
    fclose(file_pointer);

    file_pointer = fopen(file_txt_name, "w");
    if (!file_pointer) {
        printf(RED "[!] Error creating %s\n" RESET, file_txt_name);
        return 0;
    }
    fclose(file_pointer);

    printf(GREEN "\n[✔] File added successfully!\n" RESET);
    return 1;
}

/**
 * Loads file records from files_category.txt
 * @return int - Number of files loaded or -1 for error
 */
int load_file_records(void)
{
    int id;
    char name[MAX_NAME_LENGTH];

    file_pointer = fopen("files_category.txt", "r");
    if (!file_pointer)
    {
        printf(RED "\n[!] Error opening file.\n" RESET);
        return ERROR;
    }

    total_file_count = 0;
    while (fscanf(file_pointer, "%d %19s", &id, name) == 2)  // Limit input to prevent overflow
    {
        if (total_file_count >= MAX_FILES)  // Prevent buffer overflow in stored_file_records[]
        {
            printf(RED "\n[!] Error: Too many files, increase MAX_FILES.\n" RESET);
            break;
        }

        stored_file_records[total_file_count].file_id = id;
        stored_file_records[total_file_count].file_name = malloc(strlen(name) + 1);
        if (!stored_file_records[total_file_count].file_name)  // Check if malloc failed
        {
            printf(RED "\n[!] Memory allocation failed.\n" RESET);
            break;
        }
        strcpy(stored_file_records[total_file_count].file_name, name);

        printf(GREEN "%d." RESET " %s\n", id, name);
        total_file_count++;
    }

    fclose(file_pointer);
    return total_file_count;
}

/**
 * Frees memory allocated for file records
 */
void cleanup_file_records(void)
{
    for (int i = 0; i < total_file_count; i++)
    {
        free(stored_file_records[i].file_name);
    }
}

/**
 * Sets up default files needed for the application
 */
void initialize_default_files(void)
{
    // Check if "files_catogry.txt" exists, if not, create it
    file_pointer = fopen("files_category.txt", "r");
    if (!file_pointer)
    {
        file_pointer = fopen("files_category.txt", "w");
        if (file_pointer)  // Ensure it was successfully opened
        {
            fprintf(file_pointer, "1 family\n");
            fprintf(file_pointer, "2 work\n");
            fclose(file_pointer);
        }
    }
    else
    {
        fclose(file_pointer);
    }

    // Check if "family.txt" exists, if not, create it
    file_pointer = fopen("family.txt", "r");
    if (!file_pointer)
    {
        file_pointer = fopen("family.txt", "w");
        if (file_pointer) 
            fclose(file_pointer);
    }
    else
    {
        fclose(file_pointer);
    }

    // Check if "work.txt" exists, if not, create it
    file_pointer = fopen("work.txt", "r");
    if (!file_pointer)
    {
        file_pointer = fopen("work.txt", "w");
        if (file_pointer) 
            fclose(file_pointer);
    }
    else
    {
        fclose(file_pointer);
    }

    // Check if "call_history.txt" exists, if not, create it
    file_pointer = fopen("call_history.txt", "r");
    if (!file_pointer)
    {
        file_pointer = fopen("call_history.txt", "w");
        if (file_pointer) 
            fclose(file_pointer);
    }
    else
    {
        fclose(file_pointer);
    }
}

void encrypt(char number[MAX_NAME_LENGTH], char KEY)
{
    int length = strlen(number);

    for(int i = 0; i < length ;i++)
    {
        number[i] = number[i] ^ KEY ;
    }
}