#include<iostream>
#include<vector>
#include<ctime>
#include<cstdlib>


using namespace std;

// THIS FOR TO DEFINE STRUCTURE OF SINGLE CARD OR TAMPLET

struct card{
    string suit;
    string rank;
    int value;

};

//THIS FOR CREATE A DECK IN THE deck  VECTOR 

vector<card> createdeck(){
    vector<card> deck;
    string suits[]={"hearts","diamonds","clubs","spades"};
    string ranks[]={"2","3","4","5","6","7","8","9","10","J","Q","K","A"};
    for(string suit:suits){
        for(string rank:ranks){
            card card1;
            card1.suit=suit;
            card1.rank=rank;

            if(rank == "J" || rank == "Q" || rank == "K"){
                card1.value=10;
            }
            else if(rank== "A"){
                card1.value=11;
            }
            else{
                card1.value=stoi(rank);
            }
            deck.push_back(card1);
        }
    }
    return deck;
}

//TO SUFFELE THE DECK 

void shuffledeck(vector<card> &deck){
    srand(time(0));
    for(int i=0;i<deck.size();i++){
        int r=rand()%deck.size();
        swap(deck[i],deck[r]);
    }
}

//DRAW A CARD FROM DECK

card drawcard(vector<card> &deck){
    card card2=deck.back();
    deck.pop_back();
    return card2;
}

//CALCULATE HAND VALUE

int calculatevalue(vector<card> hand){
    int total=0;
    int acecount=0;
    for(card card1:hand){
        total+=card1.value;
        if(card1.rank =="A"){
            acecount++;
        }
    }
    if(total>21 && acecount>0){
        total-=10;
        acecount--;
    }
    return total;
}

//PLAYER TURN HIT OR STAND

void displayhand(string who, vector<card> hand, bool hideFirstCard = false) {
    cout << who << "'s hand: ";
    for (int i = 0; i < hand.size(); ++i) {
        if (i == 0 && hideFirstCard) {
            cout << "[Hidden], ";
        } else {
            cout << hand[i].rank << " of " << hand[i].suit << ", ";
        }
    }
    if (!hideFirstCard) {
        cout << " (Total: " << calculatevalue(hand) << ")";
    }
    cout << "\n";
}

//MAIN FUNCTION

int main() {
    vector<card> deck = createdeck();
    shuffledeck(deck);

    vector<card> playerHand;
    vector<card> dealerHand;

    // Deal two cards to player and dealer
    playerHand.push_back(drawcard(deck));
    dealerHand.push_back(drawcard(deck));
    playerHand.push_back(drawcard(deck));
    dealerHand.push_back(drawcard(deck));

    cout << "=== Welcome to Blackjack! ===\n";
    displayhand("Dealer", dealerHand); // Show one card only
    displayhand("Player", playerHand);

    // Player's Turn
    string choice;
    while (true) {
        int total = calculatevalue(playerHand);
        if (total > 21) {
            cout << "You busted! Total: " << total << "\n";
            cout << "Dealer wins!\n";
            return 0;
        }

        cout << "Hit or Stand? (h/s): ";
        cin >> choice;

        if (choice == "h") {
            playerHand.push_back(drawcard(deck));
            displayhand("Player", playerHand);
        } else if (choice == "s") {
            break;
        } else {
            cout << "Invalid choice. Please type 'h' or 's'.\n";
        }
    }

    // Dealer's Turn
    cout << "\nDealer's turn:\n";
    displayhand("Dealer", dealerHand);

    while (calculatevalue(dealerHand) < 17) {
        cout << "Dealer hits.\n";
        dealerHand.push_back(drawcard(deck));
        displayhand("Dealer", dealerHand);
    }

    int playerTotal = calculatevalue(playerHand);
    int dealerTotal = calculatevalue(dealerHand);

    cout << "\nFinal Results:\n";
    displayhand("Player", playerHand);
    displayhand("Dealer", dealerHand);

    if (dealerTotal > 21) {
        cout << "Dealer busted! You win!\n";
    } else if (playerTotal > dealerTotal) {
        cout << "You win!\n";
    } else if (dealerTotal > playerTotal) {
        cout << "Dealer wins!\n";
    } else {
        cout << "It's a tie!\n";
    }

    return 0;
}