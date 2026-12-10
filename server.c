/*******************************************************************************
 * Filename: server.c
 * Author: Gabi Heuser
 * Date: 12/8/26
 * Compile: make
 * Run: ./server
 *******************************************************************************/

 #include "banking.h"

 double balances[200] = {0};
 pthread_mutex_t balanceLock;
 FILE *fp; //filepointer to transcript log

 void* handle_request(void* arg);

 void write_to_log(FILE* fp, int accountNum, char *command, double amount, double balance, int pid);

 void handler(int sig, siginfo_t *info, void *context)
 {
    //CTRL + C causes exiting of loop and will resume at cleanup below
 }

 int main(void){
    //create pipes
    mkfifo(request_pipe, 0777);

    //handling CTRL+C
    struct sigaction sa = { 0 };
    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO;
    sigaction(SIGINT, &sa, NULL);

    //open pipes
    int request = open(request_pipe, O_RDONLY);
    int keepOpen = open(request_pipe, O_WRONLY); //lets server wait for clients
    
    if (request == -1 || keepOpen == -1){
        perror("open");
        unlink(request_pipe);
        return 1;
    }

    //create mutex
    pthread_mutex_init(&balanceLock, NULL);
    
    //open transcript log
    fp = fopen("transcriptlog.txt", "w");
    if (!fp){
        fputs("Error opening transcript log\n", stderr);
        close(request);
        close(keepOpen);
        unlink(request_pipe);
        pthread_mutex_destroy(&balanceLock);
        return 1;
    }

    Request req;

    //continuously waits until CTRL+C interrupts and returns -1
    while(read(request, &req, sizeof(req)) == sizeof(req)){
        //make a copy of the request
        Request* copy = malloc(sizeof(Request));
        if(copy == NULL){
            perror("malloc");
            continue;
        }
        *copy = req;

        pthread_t thread;
        if(pthread_create(&thread, NULL, handle_request, copy) != 0){
            perror("create");
            free(copy);
            continue;
        }
        pthread_detach(thread); //unable to synchronously join, detach instead
    }

    
    //cleanup (after CTRL+C handled)
    printf("\nServer shutting down...\n");
    fclose(fp);
    close(request);
    close(keepOpen);
    unlink(request_pipe);
    pthread_mutex_destroy(&balanceLock);
    return 0;
 }

 void* handle_request(void* arg){
    Request req = *(Request*)arg; //make local
    free(arg); //free malloced data after copying locally
    Reply rep = {0};

    pthread_mutex_lock(&balanceLock);
    if (req.account < 1 || req.account > 200){
        printf("invalid account #\n");
    } else{
        switch (req.command){
            case BALANCE:
                rep.success = 1;
                write_to_log(fp, req.account, "Check Balance", req.amount, balances[req.account - 1], req.pid);
                break;
            case DEPOSIT:
                balances[req.account - 1] += req.amount;
                rep.success = 1;
                write_to_log(fp, req.account, "Deposit", req.amount, balances[req.account - 1], req.pid);
                break;
            case WITHDRAW:
                if (balances[req.account - 1] < req.amount){
                    printf("overdraft\n");
                    write_to_log(fp, req.account, "Overdraft", req.amount, balances[req.account - 1], req.pid);
                    rep.success = 0;
                } else {
                    //sleep(5); //for testing purposes
                    balances[req.account - 1] -= req.amount;
                    rep.success = 1;
                    write_to_log(fp, req.account, "Withdrawal", req.amount, balances[req.account - 1], req.pid);
                }
                break;
        }
    }
    if (req.account >= 1 && req.account <= 200) {
            rep.balance = balances[req.account - 1];
    }

    pthread_mutex_unlock(&balanceLock);

    char client_pipe[100]; //name for client pipe based on pid
    snprintf(client_pipe, sizeof(client_pipe), reply_pipe, (int)req.pid);

    int reply = open(client_pipe, O_WRONLY); //open pipe for this client
    if (reply == -1){
        perror("open");
        return NULL;
    }
    write(reply, &rep, sizeof(rep));
    close(reply);
    return NULL;
 }

 void write_to_log(FILE* fp, int accountNum, char *command, double amount, double balance, int pid){
    time_t now = time(NULL);
    char *time_str = ctime(&now);
    if (!strcmp(command, "Check Balance")){
        fprintf(fp, "%s - Account: %d - %s - Balance: $%.2f - PID Caller: %d\n", time_str, accountNum, command, balance, pid);
    } else {
        fprintf(fp, "%s - Account: %d - %s - Amount: $%.2f - Balance: $%.2f - PID Caller: %d\n", time_str, accountNum, command, amount, balance, pid);
    }
}