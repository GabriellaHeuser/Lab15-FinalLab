/*******************************************************************************
 * Filename: server.c
 * Author: Gabi Heuser
 * Date: 12/8/26
 * Compile: make
 * Run: ./server
 *******************************************************************************/

 #include "banking.h"

 int main(void){
    //create pipes
    mkfifo(request_pipe, 0777);

    //open pipes
    int request = open(request_pipe, O_RDONLY);
    int keepOpen = open(request_pipe, O_WRONLY); //lets server wait for clients
    
    if (request == -1 || keepOpen == -1){
        perror("open");
        return 1;
    }

    double balances[200] = {0};

    
    Request req;
    Reply rep = {0};

    while(read(request, &req, sizeof(req)) == sizeof(req)){
        rep.success = 0;
        rep.balance = 0;
        if (req.account < 1 || req.account > 200){
            printf("invalid account #\n");
        } else{
            switch (req.command){
                case BALANCE:
                    rep.success = 1;
                    break;
                case DEPOSIT:
                    balances[req.account - 1] += req.amount;
                    rep.success = 1;
                    break;
                case WITHDRAW:
                    if (balances[req.account - 1] < req.amount){
                        printf("overdraft\n");
                        rep.success = 0;
                    } else {
                        balances[req.account - 1] -= req.amount;
                        rep.success = 1;
                    }
                    break;
            }
        }
        if (req.account >= 1 && req.account <= 200) {
                rep.balance = balances[req.account - 1];
        }

        char client_pipe[100]; //name for client pipe based on pid
        snprintf(client_pipe, sizeof(client_pipe), reply_pipe, (int)req.pid);

        int reply = open(client_pipe, O_WRONLY); //open pipe for this client
        if (reply == -1){
            perror("open");
            continue;
        }
        write(reply, &rep, sizeof(rep));
        close(reply);
    }

    //cleanup
    close(request);
    close(keepOpen);
    unlink(request_pipe);
    return 0;
 }