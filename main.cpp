#include <iostream>
#include <memory>
#include <limits>
#include "BoardGame_Framework.h"
#include "MemoryTTT.h"
#include "Numerical_TTT.h"

using namespace std;

int main(){

    int choice ;

do{
     cout<< "1. Play Memory TTT"<<endl;
     cout<< "2. Play Numerical TTT"<<endl;
     cout<< "3. Play Daimond Game"<<endl;  
     cout<< "4. Play Infinity TTT"<<endl;
     cout<< "5. Play Four in a Row"<<endl;
     cout<< "6. Play Four by Four TTT"<<endl;
     cout<< "7. Play Five by Five XO"<<endl;
     cout<< "8. Play Misere"<<endl;
     cout<< "9. Play Obstacles TTT "<<endl;
     cout<< "10. Play Pyramid TTT "<<endl;
     cout<< "11. Play SUS"<<endl;
     cout<< "12. Play Ultimate TTT "<<endl;
     cout<< "13. Play Word XO "<<endl;
     cout<< "0. Quit "<<endl;
    
     if(!(cin>>choice)){
        cout<<"Please enter a valid number!"<<endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        continue;
     }

switch(choice){

    case 1:{
      cout << "Yo let's play Memory TTT!"<<endl;
     
      auto ui = make_shared<MemoryTTTConsoleUI>();
      auto board = make_shared<MemoryTTTBoard>();
      auto players = ui->setup_players();

        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    }
      break;
    case 2:{
      cout << "Yo let's play Numerical TTT!"<<endl;
     
      auto ui = make_shared<NumTTT_ConsoleUI>();
      auto board = make_shared<NumTTT_Board>();
      auto players = ui->setup_players();

        bgf::GameEngine<int> game(board, players, ui);
        game.run();
    }
      break;
    case 3:{
      cout << "Yo let's play Daimond Game!"<<endl;
     
      auto ui = make_shared<DaimondGameConsoleUI>();
      auto board = make_shared<DaimondGameBoard>();
      auto players = ui->setup_players();

        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    }
      break;
  case 4: {
    cout << "Yo let's play Infinity TTT!" << endl;

    auto ui = make_shared<InfinityTTTConsoleUI>();
    auto board = make_shared<InfinityTTTBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;

case 5: {
    cout << "Yo let's play Four in a Row!" << endl;

    auto ui = make_shared<FourInARowConsoleUI>();
    auto board = make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;

case 6: {
    cout << "Yo let's play Four by Four TTT!" << endl;

    auto ui = make_shared<FourByFourTTTConsoleUI>();
    auto board = make_shared<FourByFourTTTBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;

case 7: {
    cout << "Yo let's play Five by Five XO!" << endl;

    auto ui = make_shared<FiveByFiveXOConsoleUI>();
    auto board = make_shared<FiveByFiveXO_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;

case 8: {
    cout << "Yo let's play Misere!" << endl;

    auto ui = make_shared<MisereTTTConsoleUI>();
    auto board = make_shared<MisereTTTBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;

case 9: {
    cout << "Yo let's play Obstacles TTT!" << endl;

    auto ui = make_shared<ObstaclesTTTConsoleUI>();
    auto board = make_shared<ObstaclesTTTBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;

case 10: {
    cout << "Yo let's play Pyramid TTT!" << endl;

    auto ui = make_shared<PyramidTTTConsoleUI>();
    auto board = make_shared<PyramidTTTBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;

case 11: {
    cout << "Yo let's play SUS!" << endl;

    auto ui = make_shared<SUSConsoleUI>();
    auto board = make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;

case 12: {
    cout << "Yo let's play Ultimate TTT!" << endl;

    auto ui = make_shared<UltimateTTTConsoleUI>();
    auto board = make_shared<UltimateTTTBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;

case 13: {
    cout << "Yo let's play Word XO!" << endl;

    auto ui = make_shared<wordXOConsoleUI>();
    auto board = make_shared<wordXO_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
break;
         
    case 0:
      cout << "Thanks for nothing";
      break;  
    default:
      cout << "Invalid choice. Try again."<<endl;  
}
    
}
while(choice !=0);
return 0;
}