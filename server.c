/*******************************************************************************
 *
 *
 *******************************************************************************/

 #include "banking.h"

 int main(void){
    //create pipes
    mkfifo(request_pipe, 0777);
    mkfifo(reply_pipe, 0777);

    //open pipes
    int request = open(request_pipe, O_RDONLY);
    int reply = open(reply_pipe, O_WRONLY);
    
    if (request == -1 || reply == -1){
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
        write(reply, &rep, sizeof(rep));
    }

    //cleanup
    close(request);
    close(reply);

    unlink(request_pipe);
    unlink(reply_pipe);
    return 0;
 }