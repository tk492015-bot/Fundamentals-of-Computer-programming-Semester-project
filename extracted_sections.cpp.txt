// ============================================================
// EXTRACT from SEMESTER_PROJ.cpp
// Only the code for these four requirements:
//   1. Tamper and Attack Demonstration
//   2. Data Persistence
//   3. User Interface and Error Handling
//   4. Statistics and Summary Report
//
// This is a code excerpt. It does not compile alone, because it uses
// structs, constants and helper functions from the full program.
// ============================================================

// ############################################################
// 1. TAMPER AND ATTACK DEMONSTRATION  (menu option 8)
// ############################################################
// Needs: verifyBlockchain(), showBlockList(), readInteger()

// -------------------- Tamper demonstration --------------------
// Changes some data on purpose to show that verification can catch it.
// After the test, the original data is put back.
void tamperDemo(Blockchain& chain)
{
    if (chain.blockCount == 0)
    {
        cout << "No block available." << endl;
        return;
    }

    showBlockList(chain);
    int blockNumber = readInteger("Select block to modify: ", 0,
        chain.blockCount - 1);

    Block* target = chain.firstBlock;
    while (target != 0 && target->index != blockNumber)
        target = target->next;

    if (target == 0 || target->transactionCount == 0)
    {
        cout << "No transaction available in this block." << endl;
        return;
    }

    cout << "\n1. Change transaction amount" << endl;
    cout << "2. Change previous hash" << endl;
    cout << "3. Change block data" << endl;
    cout << "4. Cancel" << endl;
    int choice = readInteger("Choose attack: ", 1, 4);

    if (choice == 4)
        return;

    // Keep the original values so we can restore them later.
    Transaction oldTransaction = target->transactions[0];
    string oldPreviousHash = target->previousHash;
    string oldBlockData = target->blockData;

    if (choice == 1)
        target->transactions[0].amount += 5;
    else if (choice == 2)
        target->previousHash = "FAKE_PREVIOUS_HASH";
    else if (choice == 3)
        target->blockData += " EDITED";

    // Run the verification again. It should find the change.
    cout << "\nVerifying after modification..." << endl;
    bool result = verifyBlockchain(chain);

    if (!result)
        cout << "RESULT: Tampering detected." << endl;
    else
        cout << "RESULT: Modification was not detected." << endl;

    // Undo the attack.
    target->transactions[0] = oldTransaction;
    target->previousHash = oldPreviousHash;
    target->blockData = oldBlockData;

    cout << "\nOriginal data restored." << endl;
    verifyBlockchain(chain);
}

// ############################################################
// 2. DATA PERSISTENCE: SAVE AND LOAD  (menu options 10 and 11)
// ############################################################
// Needs: verifyBlockchain(), findWallet(), verifySignature(), transactionData()
// The loaded chain must pass verification, so loadBlockchain() calls verifyBlockchain().

// -------------------- File handling --------------------
// Writes one transaction to the file (one value on each line).
void saveTransaction(ofstream& file, Transaction transaction)
{
    file << transaction.id << endl;
    file << transaction.senderAddress << endl;
    file << transaction.receiverAddress << endl;
    file << setprecision(12) << transaction.amount << endl;
    file << setprecision(12) << transaction.fee << endl;
    file << (long long)transaction.transactionTime << endl;
    file << transaction.signature << endl;
    file << transaction.status << endl;
}

// Reads one transaction from the file. Gives false if the data is not complete.
bool loadTransaction(ifstream& file, Transaction& transaction)
{
    long long transactionTime;
    if (!(file >> transaction.id))
        return false;
    file.ignore(10000, '\n');
    getline(file, transaction.senderAddress);
    getline(file, transaction.receiverAddress);
    file >> transaction.amount;
    file >> transaction.fee;
    file >> transactionTime;
    file.ignore(10000, '\n');
    getline(file, transaction.signature);
    getline(file, transaction.status);
    if (!file)
        return false;
    transaction.transactionTime = (time_t)transactionTime;
    return true;
}

// Saves the blocks, wallets, mempool and statistics to a text file.
bool saveBlockchain(Blockchain& chain)
{
    ofstream file(SAVE_FILE.c_str());
    if (!file)
    {
        cout << "Unable to open save file." << endl;
        return false;
    }

    file << chain.blockCount << endl;
    file << setprecision(12) << chain.miningReward << endl;
    file << chain.currentDifficulty << endl;
    Block* current = chain.firstBlock;
    while (current != 0)
    {
        file << current->index << endl;
        file << (long long)current->timestamp << endl;
        file << current->timeText << endl;
        file << current->previousHash << endl;
        file << current->merkleRoot << endl;
        file << current->blockHash << endl;
        file << current->blockData << endl;
        file << current->nonce << endl;
        file << current->difficulty << endl;
        file << current->transactionCount << endl;
        file << current->hashAttempts << endl;
        file << setprecision(12) << current->miningTime << endl;

        int i;
        for (i = 0; i < current->transactionCount; i++)
            saveTransaction(file, current->transactions[i]);

        current = current->next;
    }

    file << chain.walletCount << endl;
    int i;
    for (i = 0; i < chain.walletCount; i++)
    {
        file << chain.wallets[i].ownerName << endl;
        file << chain.wallets[i].privateKey << endl;
        file << chain.wallets[i].publicKey << endl;
        file << chain.wallets[i].address << endl;
        file << setprecision(12) << chain.wallets[i].startingBalance << endl;
        file << setprecision(12) << chain.wallets[i].balance << endl;
    }

    file << chain.pendingTransactions.count << endl;
    for (i = 0; i < chain.pendingTransactions.count; i++)
        saveTransaction(file, chain.pendingTransactions.transactions[i]);

    file << chain.nextTransactionId << endl;
    file << chain.rejectedTransactions << endl;
    file << chain.rejectedReasonCount << endl;
    for (i = 0; i < chain.rejectedReasonCount; i++)
        file << chain.rejectedReasons[i] << endl;
    file << chain.totalHashAttempts << endl;
    file.close();

    cout << "Blockchain, wallets and mempool saved successfully." << endl;
    return true;
}

// Frees the memory of every block.
void deleteAllBlocks(Blockchain& chain)
{
    Block* current = chain.firstBlock;
    while (current != 0)
    {
        Block* nextBlock = current->next;
        delete current;
        current = nextBlock;
    }
    chain.firstBlock = 0;
    chain.lastBlock = 0;
    chain.blockCount = 0;
}

// Loads everything from the file and then verifies it.
// If the verification fails, the load is rejected.
bool loadBlockchain(Blockchain& chain)
{
    ifstream file(SAVE_FILE.c_str());
    if (!file)
    {
        cout << "Save file not found." << endl;
        return false;
    }

    // Remove the old blocks from memory before loading the new ones.
    deleteAllBlocks(chain);

    int savedBlockCount;
    file >> savedBlockCount;
    file >> chain.miningReward;
    file >> chain.currentDifficulty;
    if (!file || savedBlockCount < 1 || savedBlockCount > MAX_BLOCKS ||
        chain.miningReward < 0 || chain.currentDifficulty < MIN_DIFFICULTY ||
        chain.currentDifficulty > MAX_DIFFICULTY)
    {
        cout << "Invalid block count in file." << endl;
        return false;
    }

    int blockNumber;
    for (blockNumber = 0; blockNumber < savedBlockCount; blockNumber++)
    {
        Block* newBlock = new Block;
        long long savedTime;

        file >> newBlock->index;
        file >> savedTime;
        file.ignore(10000, '\n');
        getline(file, newBlock->timeText);
        getline(file, newBlock->previousHash);
        getline(file, newBlock->merkleRoot);
        getline(file, newBlock->blockHash);
        getline(file, newBlock->blockData);
        file >> newBlock->nonce;
        file >> newBlock->difficulty;
        file >> newBlock->transactionCount;
        file >> newBlock->hashAttempts;
        file >> newBlock->miningTime;

        newBlock->timestamp = (time_t)savedTime;
        if (!file || newBlock->transactionCount < 1 ||
            newBlock->transactionCount > MAX_TRANSACTIONS)
        {
            delete newBlock;
            cout << "Invalid block information in file." << endl;
            return false;
        }

        int i;
        for (i = 0; i < newBlock->transactionCount; i++)
        {
            if (!loadTransaction(file, newBlock->transactions[i]))
            {
                delete newBlock;
                cout << "Incomplete transaction information." << endl;
                return false;
            }
        }

        newBlock->next = 0;
        addBlockToChain(chain, newBlock);
    }

    file >> chain.walletCount;
    if (!file || chain.walletCount < 1 || chain.walletCount > MAX_WALLETS)
    {
        cout << "Invalid wallet information." << endl;
        return false;
    }

    int i;
    for (i = 0; i < chain.walletCount; i++)
    {
        file.ignore(10000, '\n');
        getline(file, chain.wallets[i].ownerName);
        getline(file, chain.wallets[i].privateKey);
        getline(file, chain.wallets[i].publicKey);
        getline(file, chain.wallets[i].address);
        file >> chain.wallets[i].startingBalance;
        file >> chain.wallets[i].balance;
        if (!file)
        {
            cout << "Incomplete wallet information." << endl;
            return false;
        }
    }

    file >> chain.pendingTransactions.count;
    if (!file || chain.pendingTransactions.count < 0 ||
        chain.pendingTransactions.count > MAX_MEMPOOL)
    {
        cout << "Invalid mempool information." << endl;
        return false;
    }

    for (i = 0; i < chain.pendingTransactions.count; i++)
    {
        if (!loadTransaction(file, chain.pendingTransactions.transactions[i]))
        {
            cout << "Incomplete mempool transaction." << endl;
            return false;
        }
    }

    file >> chain.nextTransactionId;
    file >> chain.rejectedTransactions;
    file >> chain.rejectedReasonCount;
    if (!file || chain.rejectedReasonCount < 0 || chain.rejectedReasonCount > 100)
    {
        cout << "Invalid rejection-reason information." << endl;
        return false;
    }
    for (i = 0; i < chain.rejectedReasonCount; i++)
        getline(file >> ws, chain.rejectedReasons[i]);
    file >> chain.totalHashAttempts;

    if (!file || chain.nextTransactionId < 1 || chain.rejectedTransactions < 0)
    {
        cout << "Invalid saved statistics." << endl;
        return false;
    }

    file.close();
    cout << "Blockchain data loaded. Checking its integrity..." << endl;
    // The loaded chain must pass the same verification as always.
    if (!verifyBlockchain(chain))
    {
        cout << "LOAD REJECTED: the saved blockchain failed verification." << endl;
        return false;
    }

    // Pending transactions are not part of a block yet, so validate them separately.
    double reserved[MAX_WALLETS];
    for (i = 0; i < chain.walletCount; i++)
        reserved[i] = 0;
    for (i = 0; i < chain.pendingTransactions.count; i++)
    {
        Transaction pending = chain.pendingTransactions.transactions[i];
        int sender = findWallet(chain, pending.senderAddress);
        int receiver = findWallet(chain, pending.receiverAddress);
        if (sender < 0 || receiver < 0 || sender == receiver ||
            pending.amount <= 0 || pending.fee < 0 ||
            pending.status != "pending" ||
            !verifySignature(transactionData(pending), pending.signature,
                chain.wallets[sender < 0 ? 0 : sender].publicKey))
        {
            cout << "LOAD REJECTED: invalid pending transaction in mempool." << endl;
            return false;
        }
        reserved[sender] += pending.amount + pending.fee;
        if (reserved[sender] - chain.wallets[sender].balance > 0.000001)
        {
            cout << "LOAD REJECTED: mempool contains overspending." << endl;
            return false;
        }
    }

    cout << "Loaded chain and mempool passed verification." << endl;
    return true;
}

// ############################################################
// 3. USER INTERFACE AND ERROR HANDLING
// ############################################################
// 3a. Validated input, 3b. Menus, 3c. Chain explorer (block list, block details,
//     wallet balances, transaction history).

// Clears the input error and throws away the bad input, so the user can type again.
void clearInput()
{
    cin.clear();
    cin.ignore(10000, '\n');
}

// Keeps asking until the user types a whole number between minimum and maximum.
int readInteger(string message, int minimum, int maximum)
{
    int value;
    while (true)
    {
        cout << message;
        if (cin >> value && value >= minimum && value <= maximum)
            return value;
        cout << "Invalid input. Enter a number from "
            << minimum << " to " << maximum << "." << endl;
        clearInput();
    }
}

// Keeps asking until the user types a valid amount (not smaller than minimum).
double readAmount(string message, double minimum)
{
    double value;
    while (true)
    {
        cout << message;
        if (cin >> value && value >= minimum &&
            value == value && value < 1000000000000.0)
            return value;
        cout << "Invalid amount. Try again." << endl;
        clearInput();
    }
}

// Reads a full line of text (spaces are allowed).
string readText(string message)
{
    string value;
    cout << message;
    getline(cin >> ws, value);
    return value;
}

// -------------------- Main menu --------------------
// Prints the main menu.
void showMenu()
{
    cout << "\n======================================" << endl;
    cout << THEME << " | " << TEAM_NAME << endl;
    cout << "======================================" << endl;
    cout << "1. Create wallet" << endl;
    cout << "2. Show wallets" << endl;
    cout << "3. Create transaction" << endl;
    cout << "4. View mempool" << endl;
    cout << "5. Mine pending transactions" << endl;
    cout << "6. Verify blockchain" << endl;
    cout << "7. Chain explorer" << endl;
    cout << "8. Tamper / attack demonstration" << endl;
    cout << "9. Hash avalanche demonstration" << endl;
    cout << "10. Save blockchain" << endl;
    cout << "11. Load blockchain" << endl;
    cout << "12. Summary report" << endl;
    cout << "0. Exit" << endl;
}

// The program starts here. It creates the blockchain and then shows the menu
// again and again until the user chooses 0.
int main()
{
    Blockchain chain;
    initializeBlockchain(chain);

    int choice;
    do
    {
        showMenu();
        choice = readInteger("Enter your choice: ", 0, 12);

        if (choice == 1)
            createWallet(chain);
        else if (choice == 2)
            displayWallets(chain);
        else if (choice == 3)
            createTransaction(chain);
        else if (choice == 4)
            displayMempool(chain);
        else if (choice == 5)
            minePendingTransactions(chain);
        else if (choice == 6)
            verifyBlockchain(chain);
        else if (choice == 7)
            chainExplorer(chain);
        else if (choice == 8)
            tamperDemo(chain);
        else if (choice == 9)
            avalancheDemo();
        else if (choice == 10)
            saveBlockchain(chain);
        else if (choice == 11)
            loadBlockchain(chain);
        else if (choice == 12)
            showSummary(chain);

    } while (choice != 0);

    showSummary(chain);
    // Free all memory before the program ends.
    deleteAllBlocks(chain);
    cout << "\nAll dynamically allocated blocks have been deleted." << endl;
    cout << "Program ended." << endl;
    return 0;
}

// Prints all wallets with their balances.
void displayWallets(Blockchain& chain)
{
    int i;
    if (chain.walletCount == 0)
    {
        cout << "No wallets available." << endl;
        return;
    }

    cout << "\n--- Wallet List ---" << endl;
    for (i = 0; i < chain.walletCount; i++)
    {
        cout << "Wallet " << i << endl;
        cout << "Owner: " << chain.wallets[i].ownerName << endl;
        cout << "Address: " << chain.wallets[i].address << endl;
        cout << "Balance: " << fixed << setprecision(2)
            << chain.wallets[i].balance << endl;
        cout << "-----------------------------" << endl;
    }
}

// -------------------- Explorer and history --------------------
// Prints one short line for every block.
void showBlockList(Blockchain& chain)
{
    Block* current = chain.firstBlock;
    cout << "\n--- Blockchain Blocks ---" << endl;
    while (current != 0)
    {
        cout << "Block " << current->index
            << " | Hash: " << current->blockHash
            << " | Transactions: " << current->transactionCount
            << " | Difficulty: " << current->difficulty << endl;
        current = current->next;
    }
}

// Prints all details of one block.
void showBlockDetails(Blockchain& chain)
{
    int blockNumber = readInteger("Enter block number: ", 0,
        chain.blockCount - 1);
    Block* current = chain.firstBlock;
    while (current != 0 && current->index != blockNumber)
        current = current->next;

    if (current == 0)
    {
        cout << "Block not found." << endl;
        return;
    }

    cout << "\nBlock number: " << current->index << endl;
    cout << "Time: " << current->timeText << endl;
    cout << "Previous hash: " << current->previousHash << endl;
    cout << "Merkle root: " << current->merkleRoot << endl;
    cout << "Block hash: " << current->blockHash << endl;
    cout << "Nonce: " << current->nonce << endl;
    cout << "Difficulty: " << current->difficulty << endl;

    int i;
    for (i = 0; i < current->transactionCount; i++)
    {
        Transaction transaction = current->transactions[i];
        cout << transaction.senderAddress << " -> "
            << transaction.receiverAddress
            << " | Amount: " << transaction.amount
            << " | Fee: " << transaction.fee << endl;
    }
}

// Shows all confirmed transactions of one wallet.
void showTransactionHistory(Blockchain& chain)
{
    string address = readText("Enter wallet address: ");
    int walletIndex = findWallet(chain, address);
    if (walletIndex == -1)
    {
        cout << "Wallet not found." << endl;
        return;
    }

    Block* block = chain.firstBlock;
    bool found = false;
    while (block != 0)
    {
        int i;
        for (i = 0; i < block->transactionCount; i++)
        {
            Transaction transaction = block->transactions[i];
            if (transaction.senderAddress == address ||
                transaction.receiverAddress == address)
            {
                found = true;
                cout << "Block " << block->index
                    << " | Transaction " << transaction.id
                    << " | " << transaction.senderAddress
                    << " -> " << transaction.receiverAddress
                    << " | Amount: " << transaction.amount << endl;
            }
        }
        block = block->next;
    }

    if (!found)
        cout << "No confirmed transactions found for this wallet." << endl;
}

// A small menu to look at the blockchain.
void chainExplorer(Blockchain& chain)
{
    int choice;
    do
    {
        cout << "\n--- Chain Explorer ---" << endl;
        cout << "1. Show block list" << endl;
        cout << "2. Show block details" << endl;
        cout << "3. Show wallet balances" << endl;
        cout << "4. Show wallet transaction history" << endl;
        cout << "5. Back" << endl;

        choice = readInteger("Enter choice: ", 1, 5);

        if (choice == 1)
            showBlockList(chain);
        else if (choice == 2)
            showBlockDetails(chain);
        else if (choice == 3)
            displayWallets(chain);
        else if (choice == 4)
            showTransactionHistory(chain);

    } while (choice != 5);
}

// ############################################################
// 4. STATISTICS AND SUMMARY REPORT  (menu option 12, also shown at exit)
// ############################################################
// Rejection reasons are stored by recordRejection() and printed by showSummary().

// Store rejection reasons for the final session report.
void recordRejection(Blockchain& chain, string reason)
{
    chain.rejectedTransactions++;
    if (chain.rejectedReasonCount < 100)
    {
        chain.rejectedReasons[chain.rejectedReasonCount] = reason;
        chain.rejectedReasonCount++;
    }
}

// -------------------- Summary report --------------------
// Prints the statistics of the session.
void showSummary(Blockchain& chain)
{
    int totalTransactions = 0;
    int blocksMined = 0;
    double totalFees = 0;
    double totalMiningTime = 0;
    long long totalAttempts = 0;

    Block* current = chain.firstBlock;
    while (current != 0)
    {
        totalTransactions += current->transactionCount;
        totalFees += 0;
        if (current->index > 0)
        {
            blocksMined++;
            totalMiningTime += current->miningTime;
        }

        int i;
        for (i = 1; i < current->transactionCount; i++)
            totalFees += current->transactions[i].fee;

        totalAttempts += current->hashAttempts;
        current = current->next;
    }

    cout << "\n========== SESSION SUMMARY ==========" << endl;
    cout << "Blocks mined: " << blocksMined << endl;
    cout << "Total transactions (including rewards): "
        << totalTransactions << endl;
    cout << "Average mining time: "
        << (blocksMined > 0 ? totalMiningTime / blocksMined : 0)
        << " seconds" << endl;
    cout << "Total hash attempts: " << totalAttempts << endl;
    cout << "Total fees collected: " << totalFees << endl;
    cout << "Rejected transactions: " << chain.rejectedTransactions << endl;
    if (chain.rejectedReasonCount > 0)
    {
        cout << "Rejection reasons:" << endl;
        int reasonIndex;
        for (reasonIndex = 0; reasonIndex < chain.rejectedReasonCount; reasonIndex++)
            cout << " - " << chain.rejectedReasons[reasonIndex] << endl;
    }

    // Find the wallet with the highest balance.
    if (chain.walletCount > 0)
    {
        int richest = 0;
        int i;
        for (i = 1; i < chain.walletCount; i++)
            if (chain.wallets[i].balance > chain.wallets[richest].balance)
                richest = i;

        cout << "Richest wallet: " << chain.wallets[richest].ownerName
            << " (" << chain.wallets[richest].balance << " tokens)" << endl;
    }
}
