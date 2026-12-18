// ============================================================
// EXTRACT from SEMESTER_PROJ.cpp
// Only the code for these three requirements:
//   1. Custom Hash Function (with avalanche demo)
//   2. Wallets and Toy Digital Signatures
//   3. Transaction Creation and Mempool
//
// This is a code excerpt. It does not compile alone, because it uses
// structs, constants and helper functions from the full program.
// ============================================================

// ############################################################
// 1. CUSTOM HASH FUNCTION AND AVALANCHE DEMO  (menu option 9)
// ############################################################
// Our own hash: no OpenSSL and no std::hash. Same input = same output,
// and one changed character gives a very different output.
// Needs: <sstream>, <iomanip> and the ROLL_NUMBERS constant.

// -------------------- Custom hash function --------------------
// This is a student-level demonstration hash, not a secure production hash.
// Makes the starting number of our hash from the three roll numbers.
unsigned long long hashSeed()
{
    unsigned long long seed = 1469598103934665603ULL;
    int rollIndex;
    int characterIndex;

    for (rollIndex = 0; rollIndex < 3; rollIndex++)
    {
        for (characterIndex = 0;
            characterIndex < (int)ROLL_NUMBERS[rollIndex].length();
            characterIndex++)
        {
            seed = seed ^ (unsigned char)ROLL_NUMBERS[rollIndex][characterIndex];
            seed = seed * 1099511628211ULL;
        }
    }
    return seed;
}

// Our own hash function (no library is used).
// - The same input always gives the same output.
// - A small change in the input changes the output completely.
// - The result is 32 hex characters (128 bits).
string customHash(string data)
{
    unsigned long long first = hashSeed();
    unsigned long long second = 584882ULL;
    unsigned long long third = 589971ULL;
    unsigned long long fourth = 609204ULL;
    int i;

    // Step 1: mix every character of the text into four numbers.
    for (i = 0; i < (int)data.length(); i++)
    {
        unsigned long long character = (unsigned char)data[i];
        first = (first * 33) + character + i;
        second = (second * 31) ^ (character + first);
        third = (third * 37) + (character ^ second);
        fourth = (fourth * 41) ^ (character + third);
    }

    // Step 2: scramble the four numbers a few more times.
    for (i = 0; i < 4; i++)
    {
        first = (first ^ (fourth >> 4)) * 2654435761ULL;
        second = (second ^ (first << 3)) + 2246822519ULL;
        third = (third ^ (second >> 5)) * 3266489917ULL;
        fourth = (fourth ^ (third << 2)) * 668265263ULL;
    }

    // Step 3: take 32 bits from each number and write them as hex text.
    stringstream result;
    result << hex << setfill('0')
        << setw(8) << (unsigned int)(first & 0xFFFFFFFFULL)
        << setw(8) << (unsigned int)(second & 0xFFFFFFFFULL)
        << setw(8) << (unsigned int)(third & 0xFFFFFFFFULL)
        << setw(8) << (unsigned int)(fourth & 0xFFFFFFFFULL);
    return result.str();
}

// -------------------- Hash avalanche demonstration --------------------
// Changes one hex character (0-9, a-f) into its number.
int hexDigitValue(char digit)
{
    if (digit >= '0' && digit <= '9')
        return digit - '0';
    return digit - 'a' + 10;
}

// Counts how many bits are different in two hashes (one hex character = 4 bits).
int countDifferentBits(string first, string second)
{
    int difference = 0;
    int i;
    for (i = 0; i < (int)first.length() && i < (int)second.length(); i++)
    {
        unsigned int firstDigit = hexDigitValue(first[i]);
        unsigned int secondDigit = hexDigitValue(second[i]);
        unsigned int value = firstDigit ^ secondDigit;
        int bit;
        for (bit = 0; bit < 4; bit++)
            if (value & (1 << bit))
                difference++;
    }
    return difference;
}

// Shows that a tiny change in the input (one letter) gives a totally different hash.
void avalancheDemo()
{
    string firstText = "CampusToken";
    string secondText = "CampusTokeN";

    string firstHash = customHash(firstText);
    string secondHash = customHash(secondText);

    cout << "\n--- Hash Avalanche Demonstration ---" << endl;
    cout << "First input: " << firstText << endl;
    cout << "First hash: " << firstHash << endl;
    cout << "Changed input: " << secondText << endl;
    cout << "Changed hash: " << secondHash << endl;
    cout << "Different bits: "
        << countDifferentBits(firstHash, secondHash) << " out of 128" << endl;
}

// ############################################################
// 2. WALLETS AND TOY DIGITAL SIGNATURES  (menu options 1 and 2)
// ############################################################
// A wallet has a private key and a public key made from it.
// A transaction is signed with the private key and checked with the public key.
// Needs: customHash(), numberToString(), readText(), readAmount()

// -------------------- Structures --------------------
// A wallet belongs to one person. It holds the keys and the balance.
struct Wallet
{
    string ownerName;
    string privateKey;  // secret key, used to sign transactions
    string publicKey;  // made from the private key, used to check signatures
    string address;  // short name of the wallet, others use it to send tokens
    double startingBalance;  // balance when the wallet was created (used to re-check history)
    double balance;  // current balance
};

// -------------------- Toy digital signature --------------------
// The public key is mathematically related to the private key.
// This simplified signature is only for the semester-project simulation.
// Makes the public key from the private key using a simple formula.
string makePublicKey(string privateKey)
{
    stringstream input(privateKey);
    unsigned long long key = stoull(privateKey);
    return numberToString((long long)(key * 13ULL + 104729ULL));
}

// Signature = hash of the transaction text together with the private key.
string signTransaction(string transactionData, string privateKey)
{
    return customHash(transactionData + privateKey);
}

// Checks a signature. We rebuild the private key from the public key and sign again.
// If we get the same signature, then it is valid.
bool verifySignature(string transactionData, string signature,
    string publicKey)
{
    unsigned long long publicNumber = stoull(publicKey);
    if (publicNumber < 104729ULL)
        return false;

    unsigned long long privateNumber = (publicNumber - 104729ULL) / 13ULL;
    if (privateNumber * 13ULL + 104729ULL != publicNumber)
        return false;

    string recoveredPrivateKey = numberToString((long long)privateNumber);
    return signTransaction(transactionData, recoveredPrivateKey) == signature;
}

// -------------------- Wallet functions --------------------
// Looks for a wallet by its address. Gives its position, or -1 if not found.
int findWallet(Blockchain& chain, string address)
{
    int i;
    for (i = 0; i < chain.walletCount; i++)
        if (chain.wallets[i].address == address)
            return i;
    return -1;
}

// Creates a new wallet and shows its keys to the user.
void createWallet(Blockchain& chain)
{
    if (chain.walletCount >= MAX_WALLETS)
    {
        cout << "Wallet limit reached." << endl;
        return;
    }

    string owner = readText("Enter wallet owner's name: ");
    if (owner.length() == 0)
    {
        cout << "Owner name cannot be empty." << endl;
        return;
    }

    double startingBalance = readAmount("Enter starting balance: ", 0);
    int walletNumber = chain.walletCount + 1;

    Wallet newWallet;
    newWallet.ownerName = owner;
    newWallet.startingBalance = startingBalance;
    newWallet.balance = startingBalance;

    // Make a 9-digit private key from the owner's name and the wallet number.
    string privateKeyText = customHash(owner + numberToString(walletNumber));
    newWallet.privateKey = numberToString(
        (long long)(strtoull(privateKeyText.substr(0, 8).c_str(), 0, 16) % 900000000ULL + 100000000ULL));
    // The public key and the address are made from the private key.
    newWallet.publicKey = makePublicKey(newWallet.privateKey);
    newWallet.address = "WLT_" + customHash(newWallet.publicKey).substr(0, 10);

    chain.wallets[chain.walletCount] = newWallet;
    chain.walletCount++;

    cout << "\nWallet created successfully." << endl;
    cout << "Wallet number: " << chain.walletCount - 1 << endl;
    cout << "Address: " << newWallet.address << endl;
    cout << "Private key: " << newWallet.privateKey << endl;
    cout << "Keep your private key safe." << endl;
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

// ############################################################
// 3. TRANSACTION CREATION AND MEMPOOL  (menu options 3, 4 and 5)
// ############################################################
// createTransaction() checks: positive amount, existing sender and receiver,
// enough balance, no self-transfer, and a valid signature.
// Valid transactions go into the mempool, highest fee first.
// minePendingTransactions() takes them from the front of the mempool.
// Needs: signTransaction(), verifySignature(), readInteger(), readAmount(), mineBlock()

// One transfer of tokens from one wallet to another.
struct Transaction
{
    int id;  // unique transaction number
    string senderAddress;
    string receiverAddress;
    double amount;
    double fee;  // extra tokens paid to the miner
    time_t transactionTime;  // time when it was created
    string signature;  // proof that the sender approved this transaction
    string status;  // "pending" or "confirmed"
};

// Mempool = waiting room for transactions that are not mined yet.
struct Mempool
{
    Transaction transactions[MAX_MEMPOOL];
    int count;
};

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

// -------------------- Transaction functions --------------------
// Joins the main fields of a transaction into one text. This text is what gets signed.
string transactionData(Transaction transaction)
{
    return transaction.senderAddress + "|" +
        transaction.receiverAddress + "|" +
        doubleToString(transaction.amount) + "|" +
        doubleToString(transaction.fee) + "|" +
        numberToString((long long)transaction.transactionTime) + "|" +
        numberToString(transaction.id);
}

// Hash of the full transaction. It is used to build the Merkle root.
string transactionHash(Transaction transaction)
{
    return customHash(transactionData(transaction) + "|" +
        transaction.signature + "|" + transaction.status);
}

// Asks the user for the details, checks everything, and puts a valid
// transaction into the mempool. Gives true if the transaction was accepted.
bool createTransaction(Blockchain& chain)
{
    if (chain.pendingTransactions.count >= MAX_MEMPOOL)
    {
        cout << "Mempool is full." << endl;
        return false;
    }

    displayWallets(chain);
    int senderIndex = readInteger("Enter sender wallet number: ", 0,
        chain.walletCount - 1);
    int receiverIndex = readInteger("Enter receiver wallet number: ", 0,
        chain.walletCount - 1);

    // Check 1: a wallet cannot send tokens to itself.
    if (senderIndex == receiverIndex)
    {
        cout << "A wallet cannot send tokens to itself." << endl;
        recordRejection(chain, "Self-transfer is not allowed.");
        return false;
    }

    // The amount must be more than zero.
    double amount = readAmount("Enter amount: ", 0.000001);
    double fee = readAmount("Enter transaction fee: ", 0);
    string privateKey = readText("Enter sender private key: ");

    Wallet sender = chain.wallets[senderIndex];
    // Check 2: the private key must belong to the sender.
    if (privateKey != sender.privateKey)
    {
        cout << "Private key does not match sender wallet." << endl;
        recordRejection(chain, "Sender private key did not match.");
        return false;
    }

    // Add up tokens the sender has already promised in other pending transactions.
    double reservedAmount = 0;
    int i;
    for (i = 0; i < chain.pendingTransactions.count; i++)
    {
        Transaction pending = chain.pendingTransactions.transactions[i];
        if (pending.senderAddress == sender.address)
            reservedAmount += pending.amount + pending.fee;
    }

    // Check 3: the sender must have enough balance for the amount and the fee.
    if (sender.balance - reservedAmount < amount + fee)
    {
        cout << "Insufficient balance." << endl;
        recordRejection(chain, "Insufficient balance for amount and fee.");
        return false;
    }

    // Build the transaction and sign it with the private key.
    Transaction newTransaction;
    newTransaction.id = chain.nextTransactionId;
    chain.nextTransactionId++;
    newTransaction.senderAddress = sender.address;
    newTransaction.receiverAddress = chain.wallets[receiverIndex].address;
    newTransaction.amount = amount;
    newTransaction.fee = fee;
    newTransaction.transactionTime = time(0);
    newTransaction.status = "pending";
    newTransaction.signature = signTransaction(
        transactionData(newTransaction), privateKey);

    // Check 4: verify the signature using the public key.
    if (!verifySignature(transactionData(newTransaction),
        newTransaction.signature, sender.publicKey))
    {
        cout << "Signature verification failed." << endl;
        recordRejection(chain, "Transaction signature verification failed.");
        return false;
    }

    // Insert transaction in fee order: highest fee comes first.
    int position = chain.pendingTransactions.count;
    while (position > 0 &&
        chain.pendingTransactions.transactions[position - 1].fee < fee)
    {
        chain.pendingTransactions.transactions[position] =
            chain.pendingTransactions.transactions[position - 1];
        position--;
    }
    chain.pendingTransactions.transactions[position] = newTransaction;
    chain.pendingTransactions.count++;

    cout << "Transaction accepted into the mempool." << endl;
    return true;
}

// Prints all pending transactions.
void displayMempool(Blockchain& chain)
{
    int i;
    if (chain.pendingTransactions.count == 0)
    {
        cout << "Mempool is empty." << endl;
        return;
    }

    cout << "\n--- Pending Transactions (Highest Fee First) ---" << endl;
    for (i = 0; i < chain.pendingTransactions.count; i++)
    {
        Transaction transaction = chain.pendingTransactions.transactions[i];
        cout << "ID: " << transaction.id
            << " | From: " << transaction.senderAddress
            << " | To: " << transaction.receiverAddress
            << " | Amount: " << transaction.amount
            << " | Fee: " << transaction.fee << endl;
    }
}

// Takes the best transactions from the mempool and mines them into a new block.
void minePendingTransactions(Blockchain& chain)
{
    if (chain.pendingTransactions.count == 0)
    {
        cout << "There are no pending transactions to mine." << endl;
        return;
    }
    if (chain.blockCount >= MAX_BLOCKS)
    {
        cout << "Maximum block limit reached." << endl;
        return;
    }

    displayWallets(chain);
    int minerIndex = readInteger("Select miner wallet number: ", 0,
        chain.walletCount - 1);

    // Make a new block that points back to the last block of the chain.
    Block* newBlock = new Block;
    newBlock->index = chain.blockCount;
    newBlock->timeText = currentTimeText();
    newBlock->timestamp = time(0);
    newBlock->previousHash = chain.lastBlock->blockHash;
    newBlock->blockData = "CampusToken block";
    newBlock->transactionCount = 0;
    newBlock->difficulty = expectedDifficulty(chain);
    newBlock->next = 0;
    newBlock->hashAttempts = 0;
    newBlock->miningTime = 0;

    // Move transactions from the mempool into the block (highest fee first).
    // One place is kept for the reward transaction.
    while (chain.pendingTransactions.count > 0 &&
        newBlock->transactionCount < MAX_TRANSACTIONS - 1)
    {
        Transaction transaction = chain.pendingTransactions.transactions[0];
        transaction.status = "confirmed";
        newBlock->transactions[newBlock->transactionCount] = transaction;
        newBlock->transactionCount++;

        int i;
        // Shift the remaining mempool transactions one place to the left.
        for (i = 0; i < chain.pendingTransactions.count - 1; i++)
            chain.pendingTransactions.transactions[i] =
            chain.pendingTransactions.transactions[i + 1];
        chain.pendingTransactions.count--;
    }

    long long attempts = 0;
    double seconds = 0;
    mineBlock(newBlock, chain.wallets[minerIndex].address,
        chain, attempts, seconds);
    chain.totalHashAttempts += attempts;
    // The block is done: update the balances and add it to the chain.
    updateBalances(chain, newBlock);
    addBlockToChain(chain, newBlock);
    chain.currentDifficulty = newBlock->difficulty;

    cout << "Block added to the blockchain." << endl;
}
