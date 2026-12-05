
#include <iostream>
#include <iomanip>
using namespace std;

class Booth
{
    int boothNo;
    int totalVoters;
    int votes[6];

    static int totalVotes;

public:

    // Constructor
    Booth()
    {
        boothNo = 0;
        totalVoters = 0;

        for(int i = 0; i < 6; i++)
        {
            votes[i] = 0;
        }
    }

    void getData()
    {
        cout << "\nEnter Booth Number: ";
        cin >> boothNo;

        cout << "Enter Total Registered Voters: ";
        cin >> totalVoters;

        if(totalVoters < 0)
        {
            throw "Invalid number of voters!";
        }
    }

    void enterVotes()
    {
        int sum = 0;

        cout << "\nEnter votes recorded in 6 hours:\n";

        for(int i = 0; i < 6; i++)
        {
            while(true)
            {
                cout << "Hour " << i + 1 << ": ";
                cin >> votes[i];

                try
                {
                    if(votes[i] < 0)
                    {
                        throw "Votes cannot be negative!";
                    }

                    if(sum + votes[i] > totalVoters)
                    {
                        throw "Votes cannot exceed registered voters!";
                    }

                    sum = sum + votes[i];
                    totalVotes = totalVotes + votes[i];

                    break;
                }
                catch(const char *msg)
                {
                    cout << msg << endl;
                    cout << "Enter votes again.\n";
                }
            }
        }
    }

    int boothVotes()
    {
        int sum = 0;

        for(int i = 0; i < 6; i++)
        {
            sum = sum + votes[i];
        }

        return sum;
    }

    void showData()
    {
        cout << "\n-----------------------------\n";
        cout << "Booth Number: " << boothNo << endl;
        cout << "Registered Voters: " << totalVoters << endl;

        cout << "\nHourly Votes\n";
        cout << "Hour\tVotes\n";

        for(int i = 0; i < 6; i++)
        {
            cout << i + 1 << "\t" << votes[i] << endl;
        }

        cout << "Total Votes: " << boothVotes() << endl;

        double turnout = 0;

        if(totalVoters > 0)
        {
            turnout = (boothVotes() * 100.0) / totalVoters;
        }

        cout << fixed << setprecision(2);
        cout << "Turnout Percentage: " << turnout << "%\n";
    }

    int getVoters()
    {
        return totalVoters;
    }

    static double showOverallTurnout(int voters)
    {
        if(voters == 0)
            return 0;

        return (totalVotes * 100.0) / voters;
    }

    static int getTotalVotes()
    {
        return totalVotes;
    }
};

int Booth::totalVotes = 0;


class Constituency
{
    Booth b[5];
    int n;

public:

    void input()
    {
        cout << "\nEnter number of booths (maximum 5): ";
        cin >> n;

        if(n < 1 || n > 5)
        {
            throw "Invalid number of booths!";
        }

        for(int i = 0; i < n; i++)
        {
            cout << "\nEnter details of Booth " << i + 1 << endl;
            b[i].getData();
        }
    }

    void polling()
    {
        for(int i = 0; i < n; i++)
        {
            cout << "\nPolling at Booth " << i + 1 << endl;
            b[i].enterVotes();
        }
    }

    void result()
    {
        int voters = 0;

        cout << "\n\n========== BOOTH RESULTS ==========\n";

        for(int i = 0; i < n; i++)
        {
            b[i].showData();
            voters = voters + b[i].getVoters();
        }

        cout << "\n========== FINAL RESULT ==========\n";

        cout << "Total Registered Voters: " << voters << endl;
        cout << "Total Votes Polled: " << Booth::getTotalVotes() << endl;

        cout << fixed << setprecision(2);

        cout << "Overall Turnout: "
             << Booth::showOverallTurnout(voters) << "%\n";
    }
};


int main()
{
    Constituency c;

    try
    {
        cout << "====================================\n";
        cout << "   POLLING BOOTH VOTER TURNOUT\n";
        cout << "====================================\n";

        c.input();
        c.polling();
        c.result();
    }
    catch(const char *msg)
    {
        cout << "\nError: " << msg << endl;
    }

    cout << "\nProgram Finished.\n";

    return 0;
}
