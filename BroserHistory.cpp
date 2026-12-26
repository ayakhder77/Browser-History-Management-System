#include<iostream>
#include<stack>
#include<queue>
#include<string>
using namespace std;
class BrowserHistory
{
private:
	queue<string>history;
	stack<string> back;
	stack<string> forward;
	enum enChoice
	{
		visitnewpage=1,displaycurrentpage=2,displayvisitedpages = 3, searchforpage = 4, clearhistory = 5, goback = 6, goforward = 7,exit=8
	};
	void VisitNewPage()
	{
		cout << "Enter page URL you want to visit: ";
		string URL;
		getline(cin>>ws, URL);
		cout << "Visited Successfully\n\n";
		if (history.empty() || history.back() != URL)
		{
			history.push(URL);
			back.push(URL);
		}
	}
	void DisplayCurrentPage()
	{
		if (!back.empty())
			cout << "Current page is:\n" << back.top() << "\n\n";
		else
			cout << "No pages is visited\n\n";
	}
	void GoBack()
	{
		cout << "\nGo Back:\n";
		if (back.empty() || back.size() == 1)
			cout << "Couldn't go back\n";
		else

		{
			forward.push(back.top());
			back.pop();
			DisplayCurrentPage();
			
		}

	}
	void GoForward()
	{
		cout << "\nGo Forward:\n";
		if (!forward.empty())
		{
			
			back.push(forward.top());
			forward.pop();
			DisplayCurrentPage();
		}
		else
			cout << "Couldn't go forward\n\n";
	}
	void DisplayVisitedPages()
	{
		queue<string>copypages = history;
		if (copypages.empty())
		{
			cout << "Empty history\n\n";
			return;
		}
		cout << "\nBrowser history:\n";
		string front = "";
		while (!copypages.empty())
		{
			if (copypages.front() != front)
			{
				cout << copypages.front() << "\n";
				front = copypages.front();
				copypages.pop();
			}
			else
				copypages.pop();
		}
	}
	void SearchForPageInHistory()
	{
		string URL;
		cout << "Enter URL page you search for: ";
		getline(cin>>ws, URL);
		queue<string>copypages = history;
		if (copypages.empty())
		{
			cout << "History is empty\n";
			return;
		}
		while (!copypages.empty())
		{
			if (URL == copypages.front())
			{
				cout << "Page in history\n";
				return;
			}
			copypages.pop();
		}
		cout << "Page isn't in history\n";
	}
	void ClearHistory()
	{
		char answer;
		cout << "\nAre you sure you want to clear history Y || N: ";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			while (!history.empty())
				history.pop();
			while (!back.empty()) back.pop();
			while (!forward.empty()) forward.pop();
			cout << "Clear history done successfully\n\n";
		}
		else
			cout << "Clear history is canselled\n\n";
	}
	void DrawScreen()
	{
		cout << "========================================\n";
		cout << "        Browser History Manager\n";
		cout << "========================================\n";
		cout << "[1]: Visit New Page\n";
		cout << "[2]: Display Current Page\n";
		cout << "[3]: Show History\n";
		cout << "[4]: Search for Page\n";
		cout << "[5]: Clear History\n";
		cout << "[6]: Go Back\n";
		cout << "[7]: Go Forward\n";
		cout << "[8]: Exit\n";
		cout << "========================================\n";
	}
	enChoice ReadChoice()
	{
		cout << "Enter Your Choice must be from 1 to 8: ";
		int choice;
		cin >> choice;
		return (enChoice)choice;
	}
	void DisplayCounts()
	{
		cout << "Back stack: " << back.size()
			<< " | Forward stack: " << forward.size() << "\n\n";
	}
public:	
	void PerformOperations()
	{
		enChoice choice;
		do
		{
			DrawScreen();
			choice = ReadChoice();
			switch (choice)
			{
			case enChoice::clearhistory:
				ClearHistory();
				break;
			case enChoice::displaycurrentpage:
				DisplayCurrentPage();
				break;
			case enChoice::displayvisitedpages:
				DisplayVisitedPages();
				break;
			case enChoice::goback:
				GoBack();
				break;
			case enChoice::goforward:
				GoForward();
				break;
			case enChoice::visitnewpage:
				VisitNewPage();
				break;
			case enChoice::searchforpage:
				SearchForPageInHistory();
				break;
			case enChoice::exit:
				cout << "progrm end\n";
				system("pause>0");
				return;
			}
			cout << "\nPress  any key to go back main screen....\n";
			system("pause>0");
			system("cls");
		} while (choice != 8);
	}
};
int main()
{
	BrowserHistory b1;
	b1.PerformOperations();
}