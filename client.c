/*******************************************************************************
 *
 *
 *******************************************************************************/

 #include "banking.h"

 #define BUF_SIZE 100

 int main(void){
    //open pipes
    int request = open(request_pipe, O_WRONLY);
    int reply = open(reply_pipe, O_RDONLY);

    if (request == -1 || reply == -1){
        perror("open");
        return 1;
    }

    while(1){
        char buffer[BUF_SIZE];
        Request req = {0};

        printf("Enter account number: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Error reading input.\n");
            continue;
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
            continue;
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
                continue;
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

        Reply rep;
        if (read(reply, &rep, sizeof(rep)) != sizeof(rep)) {
            printf("No reply from server.\n");
            return 1;
        }

        if(rep.success){
            printf("Updated balance: %.2f\n", rep.balance);
        } else {
            printf("Transaction failed.\n");
        }
    }      

    close(request);
    close(reply);
    return 0;
 }