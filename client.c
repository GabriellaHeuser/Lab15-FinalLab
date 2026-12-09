/*******************************************************************************
 * Filename: client.c
 * Author: Gabi Heuser
 * Date: 12/8/26
 * Compile: make
 * Run: ./client
 *******************************************************************************/

 #include "banking.h"

 #define BUF_SIZE 100

 int main(void){
    //create personal pipe to get information from server
    char my_pipe[BUF_SIZE];
    snprintf(my_pipe, sizeof(my_pipe), reply_pipe, (int)getpid()); //use pid to identify specific pipe
    mkfifo(my_pipe, 0777);

    //open server's pipe
    int request = open(request_pipe, O_WRONLY);
    if (request == -1){
        perror("open");
        unlink(my_pipe);
        return 1;
    }

    while(1){
        char buffer[BUF_SIZE];
        Request req = {0};
        req.pid = getpid();

        printf("Enter account number: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Error reading input.\n");
            break;
        }
        if (!strcmp(buffer, "exit\n")){
            printf("Exiting...\n");
            break;
        }

        if (sscanf(buffer, "%d", &req.account) != 1) {
            printf("Invalid account number.\n");
            continue;
        }

        printf("Enter action from list below (by number):\n");
        printf("1 - Check Balance\n");
        printf("2 - Deposit\n");
        printf("3 - Withdraw\n");
        printf("4 - Exit\n");
        printf("Entry: ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Error reading input.\n");
            break;
        }

        if (sscanf(buffer, "%d", &req.command) != 1) {
            printf("Invalid request.\n");
            continue;
        }

        if (req.command == EXIT){
            printf("Exiting...\n");
            break;
        }
        if (req.command < BALANCE || req.command > EXIT){
            printf("Invalid choice.\n");
            continue;
        }

        if(req.command == 2 || req.command == 3){
                printf("Amount: ");
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                printf("Error reading input.\n");
                break;
            }

            if (sscanf(buffer, "%lf", &req.amount) != 1) {
                printf("Invalid amount.\n");
                continue;
            } else if(req.amount <= 0){
                printf("Must input positive amount.\n");
                continue;
            }
        }

        write(request, &req, sizeof(req));

        int reply = open(my_pipe, O_RDONLY);   // waits for the server
        if (reply == -1){
            perror("open");
            break;
        }

        Reply rep;
        //check for read error
        if (read(reply, &rep, sizeof(rep)) != sizeof(rep)) {
            printf("No reply from server.\n");
            close(reply);
            break;
        }
        close(reply);

        if(rep.success){
            printf("Updated balance: %.2f\n", rep.balance);
        } else {
            printf("Transaction failed.\n");
        }
    }      

    close(request);
    unlink(my_pipe);
    return 0;
 }