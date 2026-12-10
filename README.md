# Lab15 - Multi-Client Banking Application
CPE2600 - 121 \
Gabi Heuser

## Description
A client/server banking application using named pipes. Clients in different terminals may interact with the banking application at the same time.

## Compilation
1. Use provided Makefile by entering `make` in terminal.
2. In one terminal use `./server` to open the server.
3. In another terminal use `./client` to access the server and begin banking.

## Usage
1. Enter an account number (0-199).
2. Enter a number corresponding to: `balance` - 1, `deposit` - 2, `withdraw` - 3, or `exit` - 4.
3. For `withdraw` and `deposit`, enter an amount when asked.
4. Entering `4` closes both the client, but the server stays alive until terminated with CTRL + C.

All accounts start with a balance of $0.00.

## Transaction Log
The server writes every transaction to `transcriptlog.txt`. Each entry has the date and time, account number, action, amount, ending balance, and pid of client. The log is overwritten each time the server starts.

## Testing
To clearly show safety of overlapping calls the following steps can be taken.
1. Temporarily add `sleep(5)` in the `WITHDRAW` case just before subtraction.
2. Start server and open two client terminals.
3. From one client, deposit 100 into account 1.
4. Withdraw 90 from account 1 in the first client and within 5 seconds try to withdraw 90 from account 1 in the second client terminal.
5. One withdrawal will work, leaving account 1 at a balance of $10.00. The other withdrawal will be an overdraft and fail.
