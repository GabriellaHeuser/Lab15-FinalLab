/*******************************************************************************
 *
 *
 *******************************************************************************/
#ifndef BANK_H
#define BANK_H

//includes
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

//command int definitions
#define BALANCE  1
#define DEPOSIT  2
#define WITHDRAW 3
#define EXIT     4

//pipe names
#define request_pipe "server_request"
#define reply_pipe "server_reply"

//structs to pass

typedef struct {
    int command;
    int account;
    double amount;
} Request;

typedef struct {
    int success;
    double balance;
} Reply;

#endif