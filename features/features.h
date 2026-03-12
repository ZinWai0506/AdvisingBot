#pragma once


class features{
    public:
    


    void mainChoice(){                        //checks what option does user choose
        enum menuChoice{CLUB, FINAID, LOCATION, TRANSFER};   
        case(menuChoice){
            case 0:
            clubInfo();
            return 0;

            case 1:
            finAid();
            return 0;

            case 2:
            location();
            return 0;

            case 3;
            transfer();
            return 0;

            default:
            cout<<"Error features menuChoice";
            return 0;
        }

    }


    void clubChoice(){
        enum clubMenu{HOURS, OSA, LIST, CREATE, REGISTER};


    }


    

    void clubInfo(){
        cout<< "Would you like to know more about clubs?"<<endl;
    }
    void finAid(){
        cout<< "Would you like to know more about financial aids"<<endl;
    }
    void location(){
        cout<< "What location are you looking for?"<<endl;
    }
    void transfer(){
        cout<< "Would you like to know more more about transfer options?"<<endl;
    }



}

