#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Commit 
{
    int hash; // creates the hash data//
    string message; // creates
    Commit* next;

    Commit(int h, const string& msg) : hash(h), message(msg), next(nullptr) {}
};

class CommitHistory 
{
private:
    Commit* head; // points to the first commit //

public:
    CommitHistory() : head(nullptr) {}

    void commit(const string& message); // append//
    void log() const; //display all//
    void reset(); //Delete last commit//
    static CommitHistory merge(const CommitHistory& branch1, const CommitHistory& branch2);
    ~CommitHistory(); //Destructor//
};

// Add a commit at the end of the list
void CommitHistory::commit(const string& message) 
{
    int hash = rand() % 10000; // Simulate hash//
    Commit* newCommit = new Commit(hash, message); //creates a commit to read the hash produced above and the message written in the main.//

    if (head == nullptr) // if there is no commit history yet//
    {
        head = newCommit; //a new commit is made within the linklist, and head connects to it//
    }
    else 
    {
        Commit* temp = head; //starts the linklist at the head// 
        while (temp->next != nullptr) 
        {
            temp = temp->next; // using temp as an itorator to go through the linklist//
        }
        temp->next = newCommit; // adds a new commit to the end of the link list, and points to it//
    }

    cout << message << " (the hash is: " << hash << ")\n"; //displays the message written in main and the random hash created above//
}

// Print commit history//
void CommitHistory::log() const 
{
    if (head == nullptr) 
    { 
        return;// if there is no history, the linklist ends//
    }

    Commit* temp = head; //Starts the Link list at the head//
    while (temp) 
    {
        cout << "Hash:" << temp->hash << "|" << temp->message; //displays the hash and message written in main//
        if (temp->next != nullptr)
        {
            cout << " <---";
        }
        temp = temp->next; // Linklist continues until temp = nullptr //
    }
    cout << endl;
}

// Delete the most recent commit (from the end)
void CommitHistory::reset() 
{
    if (head == nullptr)
    { 
        return; //if there is no commits to reset/no head, this message displays//
    }

    if (!head->next) //if there is only one commit, update head//
    {
        cout << "Last commit removed (reset): " << head->message << " (hash: " << head->hash << ")";
        delete head;
        head = nullptr;
        return;
    }

    Commit* temp = head;
    while (temp->next->next != nullptr) // stop before the last node//
    {
        temp = temp->next;
    }

    cout << "Last commit removed (reset): " << temp->next->message << " (hash: " << temp->next->hash << ")\n";
    delete temp->next;
    temp->next = nullptr;
}

// Merge two histories into a new one (by appending second list to first)
CommitHistory CommitHistory::merge(const CommitHistory& branch1, const CommitHistory& branch2) {
    CommitHistory merged;

    // Copy branch1
    Commit* temp1 = branch1.head; //
    while (temp1) //first linklist adds its contents into the merged one//
    {
        merged.commit(temp1->message);
        temp1 = temp1->next;
    }

    // Copy branch2
    Commit* temp2 = branch2.head;
    while (temp2)  //Second linklist adds its contents into the merged one//
    {
        merged.commit(temp2->message);
        temp2 = temp2->next;
    }
    cout << "Branches merged." << endl;
    return merged; //the contents of the merged commit are shown//
}

// Destructor to free memory
CommitHistory::~CommitHistory() 
{
    Commit* current = head;
    while (current != nullptr) 
    {
        Commit* next = current->next; 
        delete current;
        current = next;
    }
}

int main() 
{
    srand(time(0)); // Seed RNG

    CommitHistory Master;

    Master.commit("Initial commit");
    Master.commit("Added README");
    Master.commit("Implemented login system");

    CommitHistory featureBranch;

    featureBranch.commit("start feature X");
    featureBranch.commit("Fix bug in feature X");

    cout << "\n== Master Branch ==" << endl;
    Master.log();
    cout << "\n== Feature Branch ==" << endl;
    featureBranch.log();
    cout << "\n== Reset last commit on master =="<< endl;
    Master.reset();
    Master.log();
    cout << "\n== Merged History ==" << endl;
    CommitHistory merged = CommitHistory::merge(Master, featureBranch);
    merged.reset();
    merged.log();
    cout << "\n== Master Branch Unchanged after merge==" << endl;
    Master.log();
    cout << "\n== Feature Branch Unchanged after merge==" << endl;
    featureBranch.log();
    return 0;
}
