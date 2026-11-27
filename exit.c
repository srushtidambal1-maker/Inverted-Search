/*
 * Name: srushti
 * Description: Handles the user-visible exit sequence for the application.
 * It prints a short progress animation before terminating the menu session.
 * A final message confirms that the application closed successfully.
 * Sample Input: Menu choice 6
 * Sample Output: Exiting... followed by Closed Successfully!
 */

#include"inverted.h"

/**
 * @brief Displays the exit animation and successful-close message.
 */
void exit_operation()
{    
    printf("Exiting");
    int i=3;
    while(i)
    {
        fflush(stdout);
        printf(".");
        i--;
        sleep(1);
    }
    printf("\n");
    printf("Closed Successfully!\n");
    return;
}
