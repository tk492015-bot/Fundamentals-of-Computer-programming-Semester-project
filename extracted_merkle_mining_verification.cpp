// ============================================================
// EXTRACT from SEMESTER_PROJ.cpp
// Only the code for these three requirements:
//   1. Merkle Root
//   2. Mining (Proof-of-Work)
//   3. Chain Verification
//
// This is a code excerpt. It does not compile alone, because it uses
// structs, constants and helper functions from the full program.
// ============================================================

// ############################################################
// 1. MERKLE ROOT
// ############################################################
// Combines the hashes of all transactions in a block in pairs (using arrays)
// until one root hash is left. An odd number of hashes is handled by copying
// the last hash (see the comments inside merkleRoot).
// Needs: customHash()

// Hash of the full transaction. It is used to build the Merkle root.
string transactionHash(Transaction transaction)
{
    return customHash(transactionData(transaction) + "|" +
        transaction.signature + "|" + transaction.status);
}

// -------------------- Merkle root --------------------
// If a level has an odd number of hashes, the final hash is duplicated.
// Builds the Merkle root: one hash that stands for all transactions of a block.
string merkleRoot(Transaction transactions[], int count)
{
    string hashes[MAX_TRANSACTIONS * 2];
    int i;

    // A block with no transactions gets a fixed hash.
    if (count == 0)
        return customHash("EMPTY");

    // First, make one hash for each transaction.
    for (i = 0; i < count; i++)
        hashes[i] = transactionHash(transactions[i]);

    // Join the hashes in pairs again and again until only one hash is left (the root).
    while (count > 1)
    {
        // If the number of hashes is odd, copy the last one so every hash has a partner.
        if (count % 2 == 1)
        {
            hashes[count] = hashes[count - 1];
            count++;
        }

        int newCount = 0;
        for (i = 0; i < count; i += 2)
        {
            hashes[newCount] = customHash(hashes[i] + hashes[i + 1]);
            newCount++;
        }
        count = newCount;
    }
    return hashes[0];
}

// ############################################################
// 2. MINING (PROOF-OF-WORK) AND COINBASE REWARD
// ############################################################
// mineBlock() adds the coinbase (reward) transaction, builds the Merkle root,
// then finds a nonce so that the block hash starts with enough zeros.
// It shows the attempts made and the time taken.
// Needs: customHash(), merkleRoot()

// Mining settings.
// Difficulty = how many zeros the block hash must start with.
// TARGET_SPACING = how many seconds we want between two blocks.
const int INITIAL_DIFFICULTY = 2;
const int MIN_DIFFICULTY = 1;
const int MAX_DIFFICULTY = 5;
const int TARGET_SPACING = 5;
// Tokens given to the miner for every block.
const double MINING_REWARD = 50.0;
// Fake sender name for the reward transaction (new tokens are created).
const string COINBASE = "COINBASE";

// One block of the chain. It holds some transactions and points to the next block.
struct Block
{
    int index;
    string timeText;
    string previousHash;  // hash of the block before this one (this makes the chain)
    string merkleRoot;  // one hash that stands for all transactions of the block
    string blockHash;  // hash of this block
    string blockData;
    unsigned long long nonce;  // the number the miner changes to find a good hash
    int difficulty;  // how many zeros the hash must start with
    Transaction transactions[MAX_TRANSACTIONS];  // transactions inside this block
    int transactionCount;  // how many transactions are in this block
    long long hashAttempts;  // how many hashes the miner tried
    double miningTime;  // seconds the mining took
    time_t timestamp;
    Block* next;  // pointer to the next block (linked list)
};

// -------------------- Block hash and proof of work --------------------
// Joins the important fields of a block into one text. The block hash is made from it.
string blockDataForHash(Block* block)
{
    return numberToString(block->index) + "|" +
        numberToString((long long)block->timestamp) + "|" +
        block->previousHash + "|" + block->merkleRoot + "|" +
        numberToString((long long)block->nonce) + "|" +
        numberToString(block->difficulty) + "|" + block->blockData;
}

// Hash of the whole block.
string calculateBlockHash(Block* block)
{
    return customHash(blockDataForHash(block));
}

// Proof of work rule: the hash must start with 'difficulty' zeros.
bool hasRequiredZeros(string hash, int difficulty)
{
    int i;
    for (i = 0; i < difficulty; i++)
        if (hash[i] != '0')
            return false;
    return true;
}

// Decides the difficulty for the next block.
// If the last block was mined too fast, it gets harder. If too slow, it gets easier.
int expectedDifficulty(Blockchain& chain)
{
    if (chain.lastBlock == 0 || chain.lastBlock->index == 0)
        return INITIAL_DIFFICULTY;

    Block* last = chain.lastBlock;
    Block* beforeLast = 0;
    Block* current = chain.firstBlock;

    while (current != 0 && current->next != last)
        current = current->next;

    if (current != 0)
        beforeLast = current;

    if (beforeLast == 0)
        return chain.currentDifficulty;

    double timeDifference =
        difftime(last->timestamp, beforeLast->timestamp);

    int difficulty = last->difficulty;
    // Too fast: harder. Too slow: easier. Otherwise: no change.
    if (timeDifference < TARGET_SPACING - 2)
        difficulty++;
    else if (timeDifference > TARGET_SPACING + 2)
        difficulty--;

    if (difficulty < MIN_DIFFICULTY)
        difficulty = MIN_DIFFICULTY;
    if (difficulty > MAX_DIFFICULTY)
        difficulty = MAX_DIFFICULTY;
    return difficulty;
}

// Mines a block: adds the reward transaction, builds the Merkle root,
// then tries nonces until the hash is good enough.
void mineBlock(Block* block, string minerAddress,
    Blockchain& chain, long long& attempts, double& seconds)
{
    // Add up all fees. The miner gets them together with the reward.
    double totalFees = 0;
    int i;

    for (i = 0; i < block->transactionCount; i++)
        totalFees += block->transactions[i].fee;

    // Move all transactions one place to the right to make space at position 0.
    for (i = block->transactionCount; i > 0; i--)
        block->transactions[i] = block->transactions[i - 1];

    block->transactionCount++;

    // Create the reward (coinbase) transaction at position 0. It has no real sender and no signature.
    block->transactions[0].id = chain.nextTransactionId;
    chain.nextTransactionId++;
    block->transactions[0].senderAddress = COINBASE;
    block->transactions[0].receiverAddress = minerAddress;
    block->transactions[0].amount = chain.miningReward + totalFees;
    block->transactions[0].fee = 0;
    block->transactions[0].transactionTime = time(0);
    block->transactions[0].signature = "NONE";
    block->transactions[0].status = "confirmed";

    // Merkle root of all transactions (including the reward).
    block->merkleRoot = merkleRoot(block->transactions,
        block->transactionCount);
    block->nonce = 0;
    attempts = 0;

    // Proof of work: keep changing the nonce until the hash starts with enough zeros.
    clock_t startTime = clock();
    block->blockHash = calculateBlockHash(block);

    while (!hasRequiredZeros(block->blockHash, block->difficulty))
    {
        block->nonce++;
        attempts++;
        block->blockHash = calculateBlockHash(block);
    }

    // Save how long the mining took.
    seconds = double(clock() - startTime) / CLOCKS_PER_SEC;
    block->hashAttempts = attempts;
    block->miningTime = seconds;

    cout << "Block " << block->index << " mined successfully." << endl;
    cout << "Nonce: " << block->nonce << endl;
    cout << "Attempts: " << attempts << endl;
    cout << "Time: " << seconds << " seconds" << endl;
}

// -------------------- Linked blockchain functions --------------------
// Adds a new block at the end of the linked list.
void addBlockToChain(Blockchain& chain, Block* newBlock)
{
    newBlock->next = 0;
    if (chain.firstBlock == 0)
    {
        chain.firstBlock = newBlock;
        chain.lastBlock = newBlock;
    }
    else
    {
        chain.lastBlock->next = newBlock;
        chain.lastBlock = newBlock;
    }
    chain.blockCount++;
}

// Moves tokens between wallets for every transaction of a block.
void updateBalances(Blockchain& chain, Block* block)
{
    int i;
    for (i = 0; i < block->transactionCount; i++)
    {
        Transaction transaction = block->transactions[i];
        int receiverIndex = findWallet(chain, transaction.receiverAddress);

        // Reward: the receiver gets new tokens and nobody loses any.
        if (transaction.senderAddress == COINBASE)
        {
            if (receiverIndex >= 0)
                chain.wallets[receiverIndex].balance += transaction.amount;
        }
        else
        {
            int senderIndex = findWallet(chain, transaction.senderAddress);
            if (senderIndex >= 0)
                chain.wallets[senderIndex].balance -=
                transaction.amount + transaction.fee;
            if (receiverIndex >= 0)
                chain.wallets[receiverIndex].balance += transaction.amount;
        }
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

// ############################################################
// 3. CHAIN VERIFICATION
// ############################################################
// Walks through the whole chain with pointers and checks:
//  (a) every hash is calculated again correctly
//  (b) every previous-hash link matches
//  (c) the proof-of-work condition holds
//  (d) the Merkle root matches
//  (e) every signature is valid
//  (f) no balance goes negative and no double-spend (duplicate ID) exists
// It reports the exact block and the reason for the first failure.
// Needs: calculateBlockHash(), hasRequiredZeros(), merkleRoot(),
//        verifySignature(), transactionData(), findWallet()

// -------------------- Chain verification --------------------
// Prints which block failed and why. Always gives false.
bool reportFailure(Block* block, string reason)
{
    cout << "\n[FAILED] Block " << block->index << ": "
        << reason << endl;
    return false;
}

// Checks the whole chain from the first block to the last block.
// It stops at the first problem and tells which block failed and why.
// Gives true only if everything is correct.
bool verifyBlockchain(Blockchain& chain)
{
    if (chain.firstBlock == 0)
    {
        cout << "Blockchain is empty." << endl;
        return false;
    }

    // We replay all transactions from the start and compare the result with the real balances.
    double replayedBalances[MAX_WALLETS];
    int i;
    for (i = 0; i < chain.walletCount; i++)
        replayedBalances[i] = chain.wallets[i].startingBalance;

    int transactionIds[MAX_BLOCKS * MAX_TRANSACTIONS];
    int usedIds = 0;
    Block* current = chain.firstBlock;
    Block* previous = 0;
    int expectedIndex = 0;

    // Walk through every block using the next pointer.
    while (current != 0)
    {
        if (expectedIndex >= MAX_BLOCKS)
            return reportFailure(current, "maximum block limit exceeded");

        // Check: the block number is in the right order.
        if (current->index != expectedIndex)
            return reportFailure(current, "block index is incorrect");

        // Check: the genesis block still has our team details.
        if (expectedIndex == 0 && current->blockData !=
            TEAM_NAME + "|" + MEMBER_NAMES + "|" + GENESIS_MESSAGE)
            return reportFailure(current, "genesis block identity data was changed");

        // Check: the number of transactions and the difficulty are in the allowed range.
        if (current->transactionCount < 1 ||
            current->transactionCount > MAX_TRANSACTIONS)
            return reportFailure(current, "invalid transaction count");

        if (current->difficulty < MIN_DIFFICULTY ||
            current->difficulty > MAX_DIFFICULTY)
            return reportFailure(current, "invalid mining difficulty");

        // Check (a): calculate the hash again. It must be the same as the saved hash.
        if (calculateBlockHash(current) != current->blockHash)
            return reportFailure(current, "block hash does not match its contents");

        // Check (b): the previous-hash must match the hash of the block before.
        string expectedPreviousHash = "0";
        if (previous != 0)
            expectedPreviousHash = previous->blockHash;

        if (current->previousHash != expectedPreviousHash)
            return reportFailure(current, "previous-hash link is broken");

        // Check (c): proof of work. The hash must start with enough zeros.
        if (!hasRequiredZeros(current->blockHash, current->difficulty))
            return reportFailure(current, "proof-of-work condition is not satisfied");

        // Check: the difficulty must follow the same rule that was used while mining.
        int requiredDifficulty = INITIAL_DIFFICULTY;
        if (previous != 0 && previous->index > 0)
        {
            Block* beforePrevious = chain.firstBlock;
            while (beforePrevious != 0 && beforePrevious->next != previous)
                beforePrevious = beforePrevious->next;
            if (beforePrevious != 0)
            {
                double secondsBetween = difftime(previous->timestamp,
                    beforePrevious->timestamp);
                requiredDifficulty = previous->difficulty;
                if (secondsBetween < TARGET_SPACING - 2)
                    requiredDifficulty++;
                else if (secondsBetween > TARGET_SPACING + 2)
                    requiredDifficulty--;
                if (requiredDifficulty < MIN_DIFFICULTY)
                    requiredDifficulty = MIN_DIFFICULTY;
                if (requiredDifficulty > MAX_DIFFICULTY)
                    requiredDifficulty = MAX_DIFFICULTY;
            }
        }
        if (current->difficulty != requiredDifficulty)
            return reportFailure(current, "adaptive difficulty rule is not followed");

        // Check (d): calculate the Merkle root again. It must be the same.
        if (merkleRoot(current->transactions,
            current->transactionCount) != current->merkleRoot)
            return reportFailure(current, "Merkle root does not match transactions");

        // Check: the first transaction must be the reward, and the reward amount must be correct.
        if (current->transactions[0].senderAddress != COINBASE)
            return reportFailure(current, "coinbase transaction is missing");

        double totalFees = 0;
        for (i = 1; i < current->transactionCount; i++)
            totalFees += current->transactions[i].fee;

        if (current->transactions[0].amount != chain.miningReward + totalFees)
            return reportFailure(current, "coinbase reward is incorrect");

        // Check every transaction inside this block.
        for (i = 0; i < current->transactionCount; i++)
        {
            Transaction transaction = current->transactions[i];
            int j;
            // A transaction ID may not be used twice (no duplicates).
            for (j = 0; j < usedIds; j++)
                if (transactionIds[j] == transaction.id)
                    return reportFailure(current, "duplicate transaction ID found");

            transactionIds[usedIds] = transaction.id;
            usedIds++;

            int receiverIndex = findWallet(chain, transaction.receiverAddress);
            if (receiverIndex == -1)
                return reportFailure(current, "receiver wallet does not exist");

            if (i == 0)
            {
                if (transaction.senderAddress != COINBASE ||
                    transaction.fee != 0 || transaction.amount < 0)
                    return reportFailure(current, "invalid coinbase amount or fee");
                replayedBalances[receiverIndex] += transaction.amount;
                continue;
            }

            if (transaction.senderAddress == COINBASE)
                return reportFailure(current, "coinbase transaction appears in an invalid position");

            if (transaction.amount <= 0 || transaction.fee < 0)
                return reportFailure(current, "invalid transaction amount or fee");

            // No transfer to yourself.
            if (transaction.senderAddress == transaction.receiverAddress)
                return reportFailure(current, "self-transfer found");

            int senderIndex = findWallet(chain, transaction.senderAddress);
            if (senderIndex == -1)
                return reportFailure(current, "sender wallet does not exist");

            // Check (e): the signature must be valid.
            if (!verifySignature(transactionData(transaction),
                transaction.signature,
                chain.wallets[senderIndex].publicKey))
                return reportFailure(current, "transaction signature is invalid");

            // Check (f): a balance may never become negative (no spending more than you have).
            if (replayedBalances[senderIndex] <
                transaction.amount + transaction.fee)
                return reportFailure(current, "wallet balance would become negative");

            replayedBalances[senderIndex] -=
                transaction.amount + transaction.fee;
            replayedBalances[receiverIndex] += transaction.amount;
        }

        previous = current;
        current = current->next;
        expectedIndex++;
    }

    // Check: the last-block pointer and the block count are correct.
    if (previous != chain.lastBlock || expectedIndex != chain.blockCount)
    {
        cout << "[FAILED] Blockchain first/last pointers or block count are incorrect."
            << endl;
        return false;
    }

    for (i = 0; i < chain.walletCount; i++)
    {
        // Check: the replayed balances must be the same as the real wallet balances.
        if (fabs(replayedBalances[i] - chain.wallets[i].balance) > 0.000001)
        {
            cout << "[FAILED] Block " << chain.lastBlock->index
                << ": wallet balance does not match chain history for "
                << chain.wallets[i].ownerName << endl;
            return false;
        }
    }

    cout << "\n[OK] All " << expectedIndex
        << " block(s) are valid. No changes detected." << endl;
    return true;
}
