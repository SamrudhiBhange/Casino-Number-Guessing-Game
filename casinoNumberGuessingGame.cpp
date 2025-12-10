#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

int main() {
    // Initialize random seed
    srand(time(0));
    
    // Game variables
    double balance = 0.0;
    double bet = 0.0;
    int playerGuess;
    int randomNumber;
    int minNumber = 1;
    int maxNumber = 10;
    
    // Game introduction
    cout << "========================================\n";
    cout << "    WELCOME TO CASINO NUMBER GUESSER    \n";
    cout << "========================================\n\n";
    
    // Initial deposit
    cout << "To start playing, please make an initial deposit: $";
    cin >> balance;
    
    // Input validation for deposit
    while (balance <= 0) {
        cout << "Please enter a valid deposit amount (greater than 0): $";
        cin >> balance;
    }
    
    cout << fixed << setprecision(2);
    cout << "\nYour starting balance is: $" << balance << "\n";
    
    // Main game loop
    char playAgain;
    do {
        // Display current balance
        cout << "\n----------------------------------------\n";
        cout << "Current balance: $" << balance << "\n";
        
        // Get player's bet
        cout << "\nEnter your bet amount: $";
        cin >> bet;
        
        // Validate bet
        while (bet <= 0 || bet > balance) {
            if (bet <= 0) {
                cout << "Bet must be greater than 0. Enter again: $";
            } else {
                cout << "Insufficient balance. Your balance is $" << balance << ". Enter a lower bet: $";
            }
            cin >> bet;
        }
        
        // Get player's guess
        cout << "\nGuess a number between " << minNumber << " and " << maxNumber << ": ";
        cin >> playerGuess;
        
        // Validate guess
        while (playerGuess < minNumber || playerGuess > maxNumber) {
            cout << "Invalid guess. Please enter a number between " << minNumber << " and " << maxNumber << ": ";
            cin >> playerGuess;
        }
        
        // Generate random number
        randomNumber = minNumber + (rand() % maxNumber);
        
        cout << "\nThe winning number is: " << randomNumber << "\n";
        
        // Check win/loss conditions
        if (playerGuess == randomNumber) {
            // Player wins - 3x payout
            double winnings = bet * 3;
            balance += winnings;
            cout << "\n🎉 CONGRATULATIONS! You guessed correctly! 🎉\n";
            cout << "You won: $" << winnings << "\n";
        } else if (abs(playerGuess - randomNumber) == 1) {
            // Close guess - refund bet
            cout << "\nSo close! You were off by 1. Your bet has been refunded.\n";
        } else {
            // Player loses
            balance -= bet;
            cout << "\nSorry, you lost this round. Better luck next time!\n";
        }
        
        // Display updated balance
        cout << "Your new balance is: $" << balance << "\n";
        
        // Check if player can continue
        if (balance <= 0) {
            cout << "\n💸 You're out of money! Game over. 💸\n";
            break;
        }
        
        // Ask if player wants to continue
        cout << "\nDo you want to play again? (y/n): ";
        cin >> playAgain;
        
    } while (playAgain == 'y' || playAgain == 'Y');
    
    // Game conclusion
    cout << "\n========================================\n";
    cout << "       THANKS FOR PLAYING!\n";
    cout << "       Final balance: $" << balance << "\n";
    cout << "========================================\n";
    
    return 0;
}