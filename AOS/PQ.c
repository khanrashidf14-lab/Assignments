//1. write a c program that demonstrate the use of the buffer blocks,use fixed-size buffer to store ,display and clear the buffer cleared buffer block.


#include <stdio.h>
#include <string.h>

#define BUF_SIZE 50

int main() {
    char buffer[BUF_SIZE];

    printf("Enter text: ");
    fgets(buffer, BUF_SIZE, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';

    printf("Buffer content: %s\n", buffer);

    memset(buffer, 0, BUF_SIZE);          // clear buffer
    printf("Cleared buffer: \"%s\"\n", buffer);

    return 0;
}


//2. write a c program where a parent controls a child process using signals:SIGSTOP(suspend),SIGCONT(resume), and SIGTERM(terminate).The parent takes user input('s','r','q')
// to send the respective signals,handles invalid inputs,and ensures proper child termination.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }

    if (pid == 0) {                    // child
        while (1) {
            printf("Child running (pid %d)\n", getpid());
            sleep(1);
        }
    } else {                           // parent
        char ch;
        while (1) {
            printf("Enter s(stop)/r(resume)/q(quit): ");
            scanf(" %c", &ch);
            if (ch == 's') kill(pid, SIGSTOP);
            else if (ch == 'r') kill(pid, SIGCONT);
            else if (ch == 'q') {
                kill(pid, SIGTERM);
                wait(NULL);
                break;
            } else printf("Invalid input\n");
        }
    }
    return 0;
}



// 3. Write a C program to demonstrate suspending and resuming a process using signals (SIGTSTP and SIGCONT). The program should handle these signals and manage the execution
// state of process effectively.

#include <stdio.h>
#include <unistd.h>
#include <signal.h>

static volatile sig_atomic_t resumed = 0;

void handler(int sig) {
    if (sig == SIGTSTP) {
        static const char message[] = "\nSuspending (send SIGCONT to resume)\n";
        write(STDOUT_FILENO, message, sizeof(message) - 1);
        kill(getpid(), SIGSTOP);
    } else if (sig == SIGCONT) {
        resumed = 1;
    }
}

int main() {
    signal(SIGTSTP, handler);
    signal(SIGCONT, handler);

    printf("Running... Press Ctrl+Z to suspend\n");
    while (1) {
        printf("Working...\n");
        sleep(2);
    }
    return 0;
}



// 4. Write an interactive C program to demonstrate the use of dynamic memory allocation functions.The program should handle memory allocation, reallocation, and de-allocation.

#include <stdio.h>
#include <stdlib.h>

int main() {
    int *arr, n, i, new_n;

    printf("Enter size: ");
    scanf("%d", &n);

    arr = (int *)malloc(n * sizeof(int));
    if (!arr) { printf("malloc failed\n"); return 1; }

    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++) scanf("%d", &arr[i]);

    printf("Array: ");
    for (i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    printf("Enter new size: ");
    scanf("%d", &new_n);

    arr = (int *)realloc(arr, new_n * sizeof(int));
    if (!arr) { printf("realloc failed\n"); return 1; }

    if (new_n > n) {
        printf("Enter %d more elements: ", new_n - n);
        for (i = n; i < new_n; i++) scanf("%d", &arr[i]);
    }

    printf("New array: ");
    for (i = 0; i < new_n; i++) printf("%d ", arr[i]);
    printf("\n");

    free(arr);
    printf("Memory freed\n");
    return 0;
}


// 5. Write a C program that lists all files in the current directory, allows the user to create a file with specified content, reads and displays the file&#39;s content,
// and ensures proper handling of file operations. 

#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>

int main() {
    DIR *d = opendir(".");
    struct dirent *e;
    char name[100], content[200];
    FILE *fp;

    printf("Files in current directory:\n");
    while ((e = readdir(d)) != NULL)
        printf("%s\n", e->d_name);
    closedir(d);

    printf("\nEnter filename to create: ");
    scanf("%s", name);
    getchar();                          // clear newline

    printf("Enter content: ");
    fgets(content, sizeof(content), stdin);

    fp = fopen(name, "w");
    if (!fp) { perror("fopen"); return 1; }
    fputs(content, fp);
    fclose(fp);
    printf("File created.\n");

    fp = fopen(name, "r");
    if (!fp) { perror("fopen"); return 1; }
    printf("\nFile content:\n");
    while (fgets(content, sizeof(content), fp))
        printf("%s", content);
    fclose(fp);

    return 0;
}


// 6. Write a C program to demonstrate the use of atexit() by registering three exit functions,ensuring they execute in reverse order of registration. 
// The first exit function should free dynamically allocated memory with a null check condition, while the others display appropriate messages. 

#include <stdio.h>
#include <stdlib.h>

char *ptr = NULL;

void exit1() {
    if (ptr != NULL) {
        free(ptr);
        printf("Exit1: Memory freed\n");
    } else {
        printf("Exit1: Nothing to free\n");
    }
}

void exit2() { printf("Exit2: Second handler\n"); }
void exit3() { printf("Exit3: First registered (runs last)\n"); }

int main() {
    ptr = (char *)malloc(100);
    atexit(exit1);
    atexit(exit2);
    atexit(exit3);

    printf("Main executing...\n");
    return 0;                           // handlers run in reverse order
}

// 7. Write a C program that lists all files in the current directory, allows the user to create a file with specified content, reads and displays the file’s content. 

#include <stdio.h>
#include <dirent.h>

int main() {
    DIR *d = opendir(".");
    struct dirent *e;
    char fname[50], buf[100];
    FILE *fp;

    printf("Directory contents:\n");
    while ((e = readdir(d)))
        printf("%s\n", e->d_name);
    closedir(d);

    printf("Enter new filename: ");
    scanf("%s", fname);
    getchar();

    printf("Enter content: ");
    fgets(buf, sizeof(buf), stdin);

    fp = fopen(fname, "w");
    fputs(buf, fp);
    fclose(fp);

    fp = fopen(fname, "r");
    printf("\nContent of %s:\n", fname);
    while (fgets(buf, sizeof(buf), fp))
        printf("%s", buf);
    fclose(fp);
    return 0;
}


// 8. Write a C program to read the current directory and display names, size, and type of the file. Display total number of files in the current directory.
// Also create a file with a hole in the current directory.

#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    DIR *d = opendir(".");
    struct dirent *e;
    struct stat st;
    int count = 0;

    printf("%-20s %-10s %s\n", "Name", "Size", "Type");
    while ((e = readdir(d)) != NULL) {
        if (stat(e->d_name, &st) == 0) {
            printf("%-20s %-10ld ", e->d_name, st.st_size);
            if (S_ISREG(st.st_mode)) printf("Regular\n");
            else if (S_ISDIR(st.st_mode)) printf("Directory\n");
            else printf("Other\n");
            count++;
        }
    }
    closedir(d);
    printf("Total files/entries: %d\n", count);

    // Create file with a hole
    int fd = open("holefile", O_CREAT | O_WRONLY, 0644);
    write(fd, "START", 5);
    lseek(fd, 10000, SEEK_CUR);         // create hole
    write(fd, "END", 3);
    close(fd);
    printf("File 'holefile' with hole created.\n");

    return 0;
}
