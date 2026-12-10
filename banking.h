/*******************************************************************************
 * Filename: banking.h
 * Author: Gabi Heuser
 * Date: 12/8/26
 * Description: header file for server.c and client.c
 *******************************************************************************/
#ifndef BANK_H
#define BANK_H

//includes
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>

//command int definitions
#define BALANCE  1
#define DEPOSIT  2
#define WITHDRAW 3
#define EXIT     4

//pipe names
#define request_pipe "server_request"
#define reply_pipe "reply_%d"

//structs to pass

typedef struct {
    int command;
    int account;
    double amount;
    pid_t pid;
} Request;

typedef struct {
    int success;
    double balance;
} Reply;

#endif