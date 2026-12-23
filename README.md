# Fundamentals-of-Computer-programming-Semester-project
# CampusToken

A small blockchain we built in C++ for our semester project. The idea is a food-token economy on campus: students have wallets, send tokens to each other, and miners put those transfers into blocks.

Everything is in one file (`SEMESTER_PROJ.cpp`), runs in the terminal, and uses only the standard library.

**Team: Tx developers**

| Name | Roll No. |
|------|----------|
| Muhammad Talha Saud Khan | 606424 |
| Fahad Hasan | 609204 |
| Muhammad Abdullah | 584882 |

Git repository: (https://github.com/tk492015-bot/Fundamentals-of-Computer-programming-Semester-project)

## What it does

- Create wallets with a private key, public key and address
- Sign every transaction and check the signature before accepting it
- Keep pending transactions in a mempool, highest fee first
- Mine blocks with proof-of-work using our own 128-bit hash function (no OpenSSL, no `std::hash`)
- Build a Merkle root for the transactions in each block
- Change the mining difficulty automatically depending on how fast blocks are being mined
- Pay the miner 50 tokens plus the fees from the block (coinbase transaction)
- Verify the whole chain and report the exact block and reason for the first failure
- Show a tampering attack and a hash avalanche demo
- Save the chain, wallets and mempool to a file and load them back (the loaded data must pass verification)
- Show a session summary with statistics and the reasons for rejected transactions

## How to compile and run

Compile in Visual Studio:
Create a Console App project.
Add SEMESTER_PROJ.cpp to it. If the project already has its own main, remove that file.
Build with Ctrl + Shift + B.
Run in cmd: the section tells the reader to cd into the project's x64\Debug folder and run the .exe from there.
Save file: campustoken.txt appears in whichever folder you run the program from.

## Menu guide

```
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
```

**1. Create wallet.** Enter a name and a starting balance. The program prints the wallet number, address and private key. Copy the private key somewhere, you need it to send tokens.

**2. Show wallets.** Lists every wallet with its number, owner, address and balance.

**3. Create transaction.** Pick the sender and receiver by wallet number, then enter the amount, the fee, and the sender's private key. If everything is fine the transaction goes into the mempool. It is rejected if you send to the same wallet, use the wrong private key, don't have enough balance (tokens already tied up in your other pending transactions count too), or the signature check fails. Every rejection is counted and its reason is saved for the summary.

**4. View mempool.** Shows the transactions waiting to be mined. The ones with the highest fee are at the top.

**5. Mine pending transactions.** Choose which wallet is the miner. The program takes up to 9 transactions from the mempool, adds the reward transaction for the miner, and mines the block. It shows the nonce, the number of attempts and the time taken. Balances are updated once the block is added.

**6. Verify blockchain.** Goes through every block and checks that nothing was changed. It prints `[OK]` if the chain is fine, or `[FAILED]` with the block number and the reason.

**7. Chain explorer.** A small sub-menu where you can see the list of blocks, the details of one block, wallet balances, or all confirmed transactions for one wallet address.

**8. Tamper / attack demonstration.** Choose a block and one of three attacks (change an amount, change the previous hash, or change the block data). The program verifies the chain, shows that the change was caught, then puts the original data back.

**9. Hash avalanche demonstration.** Hashes `CampusToken` and `CampusTokeN` (one letter different) and shows how many of the 128 bits changed.

**10. Save blockchain.** Writes the blocks, wallets, mempool and statistics to a file called `campustoken.txt` in the folder you ran the program from.

**11. Load blockchain.** Reads that file back in and verifies the chain and the mempool straight away. If the file was edited or is damaged, the load is rejected and the program tells you why.

**12. Summary report.** Shows blocks mined, total transactions, average mining time, total hash attempts, total fees, rejected transactions (with the reason for each) and the richest wallet. It is also printed when you exit.

**0. Exit.** Prints the summary, frees the memory and closes.

## Sample session

Block 0 mined successfully.
Nonce: 57
Attempts: 57
Time: 0.000127 seconds

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: Enter wallet owner's name: Enter starting balance: 
Wallet created successfully.
Wallet number: 1
Address: WLT_afec44a4d0
Private key: 240536200
Keep your private key safe.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: Enter wallet owner's name: Enter starting balance: 
Wallet created successfully.
Wallet number: 2
Address: WLT_3aa41fd0da
Private key: 370584115
Keep your private key safe.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: Enter wallet owner's name: Enter starting balance: 
Wallet created successfully.
Wallet number: 3
Address: WLT_0a7e66d075
Private key: 155592853
Keep your private key safe.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: Invalid input. Enter a number from 0 to 12.
Enter your choice: Invalid input. Enter a number from 0 to 12.
Enter your choice: 
--- Wallet List ---
Wallet 0
Owner: Treasury
Address: WLT_9c3d3997e0
Balance: 50.00
-----------------------------
Wallet 1
Owner: Ali
Address: WLT_afec44a4d0
Balance: 100.00
-----------------------------
Wallet 2
Owner: Sara
Address: WLT_3aa41fd0da
Balance: 50.00
-----------------------------
Wallet 3
Owner: Omar
Address: WLT_0a7e66d075
Balance: 30.00
-----------------------------

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Wallet List ---
Wallet 0
Owner: Treasury
Address: WLT_9c3d3997e0
Balance: 50.00
-----------------------------
Wallet 1
Owner: Ali
Address: WLT_afec44a4d0
Balance: 100.00
-----------------------------
Wallet 2
Owner: Sara
Address: WLT_3aa41fd0da
Balance: 50.00
-----------------------------
Wallet 3
Owner: Omar
Address: WLT_0a7e66d075
Balance: 30.00
-----------------------------
Enter sender wallet number: Enter receiver wallet number: A wallet cannot send tokens to itself.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Wallet List ---
Wallet 0
Owner: Treasury
Address: WLT_9c3d3997e0
Balance: 50.00
-----------------------------
Wallet 1
Owner: Ali
Address: WLT_afec44a4d0
Balance: 100.00
-----------------------------
Wallet 2
Owner: Sara
Address: WLT_3aa41fd0da
Balance: 50.00
-----------------------------
Wallet 3
Owner: Omar
Address: WLT_0a7e66d075
Balance: 30.00
-----------------------------
Enter sender wallet number: Enter receiver wallet number: Enter amount: Enter transaction fee: Enter sender private key: Private key does not match sender wallet.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Wallet List ---
Wallet 0
Owner: Treasury
Address: WLT_9c3d3997e0
Balance: 50.00
-----------------------------
Wallet 1
Owner: Ali
Address: WLT_afec44a4d0
Balance: 100.00
-----------------------------
Wallet 2
Owner: Sara
Address: WLT_3aa41fd0da
Balance: 50.00
-----------------------------
Wallet 3
Owner: Omar
Address: WLT_0a7e66d075
Balance: 30.00
-----------------------------
Enter sender wallet number: Enter receiver wallet number: Enter amount: Enter transaction fee: Enter sender private key: Insufficient balance.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Wallet List ---
Wallet 0
Owner: Treasury
Address: WLT_9c3d3997e0
Balance: 50.00
-----------------------------
Wallet 1
Owner: Ali
Address: WLT_afec44a4d0
Balance: 100.00
-----------------------------
Wallet 2
Owner: Sara
Address: WLT_3aa41fd0da
Balance: 50.00
-----------------------------
Wallet 3
Owner: Omar
Address: WLT_0a7e66d075
Balance: 30.00
-----------------------------
Enter sender wallet number: Enter receiver wallet number: Enter amount: Enter transaction fee: Enter sender private key: Transaction accepted into the mempool.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Wallet List ---
Wallet 0
Owner: Treasury
Address: WLT_9c3d3997e0
Balance: 50.00
-----------------------------
Wallet 1
Owner: Ali
Address: WLT_afec44a4d0
Balance: 100.00
-----------------------------
Wallet 2
Owner: Sara
Address: WLT_3aa41fd0da
Balance: 50.00
-----------------------------
Wallet 3
Owner: Omar
Address: WLT_0a7e66d075
Balance: 30.00
-----------------------------
Enter sender wallet number: Enter receiver wallet number: Enter amount: Enter transaction fee: Enter sender private key: Transaction accepted into the mempool.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Wallet List ---
Wallet 0
Owner: Treasury
Address: WLT_9c3d3997e0
Balance: 50.00
-----------------------------
Wallet 1
Owner: Ali
Address: WLT_afec44a4d0
Balance: 100.00
-----------------------------
Wallet 2
Owner: Sara
Address: WLT_3aa41fd0da
Balance: 50.00
-----------------------------
Wallet 3
Owner: Omar
Address: WLT_0a7e66d075
Balance: 30.00
-----------------------------
Enter sender wallet number: Enter receiver wallet number: Enter amount: Enter transaction fee: Enter sender private key: Transaction accepted into the mempool.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Pending Transactions (Highest Fee First) ---
ID: 3 | From: WLT_3aa41fd0da | To: WLT_0a7e66d075 | Amount: 10.00 | Fee: 5.00
ID: 4 | From: WLT_0a7e66d075 | To: WLT_afec44a4d0 | Amount: 5.00 | Fee: 3.00
ID: 2 | From: WLT_afec44a4d0 | To: WLT_3aa41fd0da | Amount: 20.00 | Fee: 1.00

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Wallet List ---
Wallet 0
Owner: Treasury
Address: WLT_9c3d3997e0
Balance: 50.00
-----------------------------
Wallet 1
Owner: Ali
Address: WLT_afec44a4d0
Balance: 100.00
-----------------------------
Wallet 2
Owner: Sara
Address: WLT_3aa41fd0da
Balance: 50.00
-----------------------------
Wallet 3
Owner: Omar
Address: WLT_0a7e66d075
Balance: 30.00
-----------------------------
Select miner wallet number: Block 1 mined successfully.
Nonce: 130
Attempts: 130
Time: 0.00 seconds
Block added to the blockchain.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: Mempool is empty.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
[OK] All 2 block(s) are valid. No changes detected.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Chain Explorer ---
1. Show block list
2. Show block details
3. Show wallet balances
4. Show wallet transaction history
5. Back
Enter choice: 
--- Blockchain Blocks ---
Block 0 | Hash: 00143bfe69add756f7391b2f47c0098e | Transactions: 1 | Difficulty: 2
Block 1 | Hash: 00875f7cbe51c7e94fccc23cfa00e84c | Transactions: 4 | Difficulty: 2

--- Chain Explorer ---
1. Show block list
2. Show block details
3. Show wallet balances
4. Show wallet transaction history
5. Back
Enter choice: Enter block number: 
Block number: 1
Time: 1797574414
Previous hash: 00143bfe69add756f7391b2f47c0098e
Merkle root: 2baf1505ed2bc5642386271744678304
Block hash: 00875f7cbe51c7e94fccc23cfa00e84c
Nonce: 130
Difficulty: 2
COINBASE -> WLT_0a7e66d075 | Amount: 59.00 | Fee: 0.00
WLT_3aa41fd0da -> WLT_0a7e66d075 | Amount: 10.00 | Fee: 5.00
WLT_0a7e66d075 -> WLT_afec44a4d0 | Amount: 5.00 | Fee: 3.00
WLT_afec44a4d0 -> WLT_3aa41fd0da | Amount: 20.00 | Fee: 1.00

--- Chain Explorer ---
1. Show block list
2. Show block details
3. Show wallet balances
4. Show wallet transaction history
5. Back
Enter choice: 
--- Wallet List ---
Wallet 0
Owner: Treasury
Address: WLT_9c3d3997e0
Balance: 50.00
-----------------------------
Wallet 1
Owner: Ali
Address: WLT_afec44a4d0
Balance: 84.00
-----------------------------
Wallet 2
Owner: Sara
Address: WLT_3aa41fd0da
Balance: 55.00
-----------------------------
Wallet 3
Owner: Omar
Address: WLT_0a7e66d075
Balance: 91.00
-----------------------------

--- Chain Explorer ---
1. Show block list
2. Show block details
3. Show wallet balances
4. Show wallet transaction history
5. Back
Enter choice: Enter wallet address: Block 1 | Transaction 4 | WLT_0a7e66d075 -> WLT_afec44a4d0 | Amount: 5.00
Block 1 | Transaction 2 | WLT_afec44a4d0 -> WLT_3aa41fd0da | Amount: 20.00

--- Chain Explorer ---
1. Show block list
2. Show block details
3. Show wallet balances
4. Show wallet transaction history
5. Back
Enter choice: 
======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Blockchain Blocks ---
Block 0 | Hash: 00143bfe69add756f7391b2f47c0098e | Transactions: 1 | Difficulty: 2
Block 1 | Hash: 00875f7cbe51c7e94fccc23cfa00e84c | Transactions: 4 | Difficulty: 2
Select block to modify: 
1. Change transaction amount
2. Change previous hash
3. Change block data
4. Cancel
Choose attack: 
Verifying after modification...

[FAILED] Block 1: Merkle root does not match transactions
RESULT: Tampering detected.

Original data restored.

[OK] All 2 block(s) are valid. No changes detected.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Blockchain Blocks ---
Block 0 | Hash: 00143bfe69add756f7391b2f47c0098e | Transactions: 1 | Difficulty: 2
Block 1 | Hash: 00875f7cbe51c7e94fccc23cfa00e84c | Transactions: 4 | Difficulty: 2
Select block to modify: 
1. Change transaction amount
2. Change previous hash
3. Change block data
4. Cancel
Choose attack: 
Verifying after modification...

[FAILED] Block 1: block hash does not match its contents
RESULT: Tampering detected.

Original data restored.

[OK] All 2 block(s) are valid. No changes detected.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Blockchain Blocks ---
Block 0 | Hash: 00143bfe69add756f7391b2f47c0098e | Transactions: 1 | Difficulty: 2
Block 1 | Hash: 00875f7cbe51c7e94fccc23cfa00e84c | Transactions: 4 | Difficulty: 2
Select block to modify: 
1. Change transaction amount
2. Change previous hash
3. Change block data
4. Cancel
Choose attack: 
Verifying after modification...

[FAILED] Block 1: block hash does not match its contents
RESULT: Tampering detected.

Original data restored.

[OK] All 2 block(s) are valid. No changes detected.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Blockchain Blocks ---
Block 0 | Hash: 00143bfe69add756f7391b2f47c0098e | Transactions: 1 | Difficulty: 2
Block 1 | Hash: 00875f7cbe51c7e94fccc23cfa00e84c | Transactions: 4 | Difficulty: 2
Select block to modify: 
1. Change transaction amount
2. Change previous hash
3. Change block data
4. Cancel
Choose attack: 
======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
--- Hash Avalanche Demonstration ---
First input: CampusToken
First hash: 90f9d3965df42f033fb1dd39d3da83ce
Changed input: CampusTokeN
Changed hash: 88302201f0c553eb961428e748738872
Different bits: 70 out of 128

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: Blockchain, wallets and mempool saved successfully.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: Blockchain data loaded. Checking its integrity...

[OK] All 2 block(s) are valid. No changes detected.
Loaded chain and mempool passed verification.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: There are no pending transactions to mine.

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
========== SESSION SUMMARY ==========
Blocks mined: 1
Total transactions (including rewards): 5
Average mining time: 0.00 seconds
Total hash attempts: 187
Total fees collected: 9.00
Rejected transactions: 3
Rejection reasons:
 - Self-transfer is not allowed.
 - Sender private key did not match.
 - Insufficient balance for amount and fee.
Richest wallet: Omar (91.00 tokens)

======================================
Campus food-token economy | Tx developers
======================================
1. Create wallet
2. Show wallets
3. Create transaction
4. View mempool
5. Mine pending transactions
6. Verify blockchain
7. Chain explorer
8. Tamper / attack demonstration
9. Hash avalanche demonstration
10. Save blockchain
11. Load blockchain
12. Summary report
0. Exit
Enter your choice: 
========== SESSION SUMMARY ==========
Blocks mined: 1
Total transactions (including rewards): 5
Average mining time: 0.00 seconds
Total hash attempts: 187
Total fees collected: 9.00
Rejected transactions: 3
Rejection reasons:
 - Self-transfer is not allowed.
 - Sender private key did not match.
 - Insufficient balance for amount and fee.
Richest wallet: Omar (91.00 tokens)

All dynamically allocated blocks have been deleted.
Program ended.
Enter wallet owner's name: Sara
Enter starting balance: 50

Wallet created successfully.
Wallet number: 2
Address: WLT_3aa41fd0da
Private key: 370584115

Enter your choice: 3
Enter sender wallet number: 1
Enter receiver wallet number: 1
A wallet cannot send tokens to itself.

Enter your choice: 3
Enter sender wallet number: 1
Enter receiver wallet number: 2
Enter amount: 20
Enter transaction fee: 1
Enter sender private key: 240536200
Transaction accepted into the mempool.

Enter your choice: 4
--- Pending Transactions (Highest Fee First) ---
ID: 2 | From: WLT_afec44a4d0 | To: WLT_3aa41fd0da | Amount: 20.00 | Fee: 1.00

Enter your choice: 5
Select miner wallet number: 2
Block 1 mined successfully.
Nonce: 410
Attempts: 410
Block added to the blockchain.

Enter your choice: 6
[OK] All 2 block(s) are valid. No changes detected.

Enter your choice: 8
Select block to modify: 1
1. Change transaction amount
Choose attack: 1

Verifying after modification...
[FAILED] Block 1: Merkle root does not match transactions
RESULT: Tampering detected.
Original data restored.
[OK] All 2 block(s) are valid. No changes detected.

Enter your choice: 10
Blockchain, wallets and mempool saved successfully.

Enter your choice: 12
========== SESSION SUMMARY ==========
Blocks mined: 1
Total transactions (including rewards): 3
Average mining time: 0.00 seconds
Total hash attempts: 610
Total fees collected: 1.00
Rejected transactions: 1
Rejection reasons:
 - Self-transfer is not allowed.
Richest wallet: Sara (121.00 tokens)
```

The balances make sense: Ali sent 20 plus a fee of 1, so 100 - 21 = 79. Sara got the 20, and as the miner she also got the 50 reward and the 1 fee, so 50 + 20 + 51 = 121.

## How it works (short version)

Each block stores the hash of the block before it, so if someone edits an old block, every link after it breaks. That is what option 6 and option 8 show.

To mine a block, the program keeps changing a number called the nonce until the block's hash starts with enough zeros. The required number of zeros is the difficulty. It starts at 2 and stays between 1 and 5. We aim for about 5 seconds between blocks: if the last two blocks were mined less than 3 seconds apart the difficulty goes up by one, and if they were more than 7 seconds apart it goes down by one.

Transactions are signed by hashing the transaction details together with the sender's private key. The Merkle root is made by hashing the transactions in pairs until only one hash is left. If there is an odd number of hashes at some level, the last one is copied so it has a partner.

When verifying, the program walks through the chain with pointers and checks: every hash is calculated again correctly, every previous-hash link matches, the proof-of-work condition holds, the Merkle root matches, every signature is valid, and no balance goes negative and no transaction ID is used twice.

Limits: 100 wallets, 100 blocks, 10 transactions per block (including the reward), 100 pending transactions. These are constants at the top of the file if you want to change them.

## Things to know

This is a learning project, not a real cryptocurrency. The hash function and the signature scheme are our own simple versions and are not secure. For example, the public key can be turned back into the private key, and private keys are saved in plain text in the save file. There is also no network, it is just one program on one computer.

## Git history

Repository link is at the top. Everyone in the team committed their own work.

- Muhammad Talha Saud Khan: <Merkle root,Mining,Chain verification>
- Fahad Hasan: <wallet,Hash,Mempool>
- Muhammad Abdullah: <Tampering, Datapersistance, User interface, Summary >
