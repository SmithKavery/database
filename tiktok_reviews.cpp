#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cctype>
using namespace std;

// Maximum number of reviews allowed
const int MAX_REVIEWS = 100;

// Structure for a single review
struct Review {
    string trendName;
    int rating;
    string reviewer;
};

// Function prototypes
void loadReviews(Review reviews[], int &count);
void saveReviews(const Review reviews[], int count);
void displayAll(const Review reviews[], int count);
void searchReview(const Review reviews[], int count);
void addReview(Review reviews[], int &count);

string toLower(string s);

int main() {
    Review reviews[MAX_REVIEWS];
    int reviewCount = 0;

    loadReviews(reviews, reviewCount);

    int choice;
    do {
        cout << "\n=== TikTok Review Database ===\n";
        cout << "1. View All Reviews\n";
        cout << "2. Search for a Trend/Influencer\n";
        cout << "3. Add a New Review\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Clear newline after entering choice

        switch (choice) {
            case 1:
                displayAll(reviews, reviewCount);
                break;
            case 2:
                searchReview(reviews, reviewCount);
                break;
            case 3:
                addReview(reviews, reviewCount);
                saveReviews(reviews, reviewCount);
                break;
            case 4:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}

// Converts a string to lowercase (for case-insensitive search)
string toLower(string s) {
    for (char &c : s) c = tolower(c);
    return s;
}

// Load existing reviews from file
void loadReviews(Review reviews[], int &count) {
    ifstream file("tiktok_reviews.txt");
    if (!file) {
        cout << "No existing review file found. Starting a new database.\n";
        return;
    }

    while (file >> ws && !file.eof() && count < MAX_REVIEWS) {
        getline(file, reviews[count].trendName, '\t');
        file >> reviews[count].rating >> ws;
        getline(file, reviews[count].reviewer);
        count++;
    }

    file.close();
}

// Save reviews to file
void saveReviews(const Review reviews[], int count) {
    ofstream file("tiktok_reviews.txt");
    for (int i = 0; i < count; i++) {
        file << reviews[i].trendName << '\t'
             << reviews[i].rating << '\t'
             << reviews[i].reviewer << '\n';
    }
    file.close();
}

// Display all reviews in a formatted table
void displayAll(const Review reviews[], int count) {
    if (count == 0) {
        cout << "No reviews found.\n";
        return;
    }

    cout << left << setw(25) << "TikTok Trend"
         << setw(10) << "Rating"
         << setw(15) << "Reviewer" << "\n";
    cout << string(50, '-') << "\n";

    for (int i = 0; i < count; i++) {
        cout << left << setw(25) << reviews[i].trendName
             << setw(10) << reviews[i].rating
             << setw(15) << reviews[i].reviewer << "\n";
    }
}

// Search for a trend/influencer
void searchReview(const Review reviews[], int count) {
    if (count == 0) {
        cout << "No reviews to search.\n";
        return;
    }

    string name;
    cout << "Enter trend/influencer name: ";
    getline(cin, name);
    string searchTerm = toLower(name);

    bool found = false;
    for (int i = 0; i < count; i++) {
        if (toLower(reviews[i].trendName) == searchTerm) {
            cout << "Trend: " << reviews[i].trendName
                 << ", Rating: " << reviews[i].rating
                 << ", Reviewed by: " << reviews[i].reviewer << "\n";
            found = true;
        }
    }

    if (!found)
        cout << "No review found for \"" << name << "\".\n";
}

// Add a new review
void addReview(Review reviews[], int &count) {
    if (count >= MAX_REVIEWS) {
        cout << "Database full! Cannot add more reviews.\n";
        return;
    }

    cout << "Enter trend/influencer name: ";
    getline(cin, reviews[count].trendName);

    cout << "Enter rating (1-10): ";
    cin >> reviews[count].rating;
    cin.ignore();

    cout << "Enter reviewer name: ";
    getline(cin, reviews[count].reviewer);

    count++;

    cout << "Review added successfully!\n";
}

