#include <iostream>
#include <cstring>
using namespace std;

const int MAX_ITEMS = 10;
const int MAX_CAPACITY = 1000;

// Variables to store results for comparison
int bruteCal=0, bruteWeight=0;
int dpCal=0, dpWeight=0;
int fracCal=0, fracWeight=0;
int heurCal=0, heurWeight=0;

// Sort items by calorie/weight descending
void sortByDensity(string names[], int calorie[], int weight[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-1-i; j++) {
            double r1 = (double)calorie[j]/weight[j];
            double r2 = (double)calorie[j+1]/weight[j+1];
            if (r1 < r2) {
                swap(calorie[j], calorie[j+1]);
                swap(weight[j], weight[j+1]);
                swap(names[j], names[j+1]);
            }
        }
    }
}

// Print all items
void printItems(string names[], int calorie[], int weight[], int n) {
    cout << "\n          Food Chart (10 Items) \n";
    cout << "--------------------------------------------\n";
    cout << "Name\t\tCalories\tWeight(g)\n";
    cout << "--------------------------------------------\n";
    for (int i=0;i<n;i++)
        cout << names[i] << "\t\t" << calorie[i] << "\t\t" << weight[i] << "\n";
    cout << "--------------------------------------------\n";
}

// Brute Force
void bruteForceKnapsackSimple(string names[], int cal[], int wt[], int n, int cap) {
    cout << "\n=== Brute Force ===\n";

    int bestCalories = 0, bestCombination = 0, totalWt=0;
    int totalCombinations = 1 << n;

    for (int mask=0; mask<totalCombinations; mask++){
        int sumCal=0, sumWt=0;
        for(int i=0;i<n;i++)
            if(mask & (1<<i)){
                sumCal+=cal[i]; sumWt+=wt[i];
            }
        if(sumWt<=cap && sumCal>bestCalories){
            bestCalories=sumCal; bestCombination=mask;
        }
    }

    cout <<"\nFoods chosen:\n";
    for(int i=0;i<n;i++){
        if(bestCombination & (1<<i)){
            cout << "  " << names[i] << " (" << cal[i] << " cal, " << wt[i] << " g)\n";
            totalWt+=wt[i];
        }
    }

    cout<<"\n";
    cout << "Total calories = " << bestCalories << "\n";
    cout << "Total weight = " << totalWt << " g\n";
    cout << "--------------------------------------------\n";

    bruteCal=bestCalories; bruteWeight=totalWt;
}

//Dynamic Programming
int dp[MAX_ITEMS+1][MAX_CAPACITY+1];
void dpKnapsack(string names[], int calorie[], int weight[], int n, int cap){
    cout << "\n=== Dynamic Programming (0/1 Knapsack) ===\n";

    for(int i=0;i<=n;i++)
        for(int w=0;w<=cap;w++)
            dp[i][w]=0;

    for(int i=1;i<=n;i++){
        for(int w=0;w<=cap;w++){
            dp[i][w]=dp[i-1][w];
            if(weight[i-1]<=w){
                int temp=calorie[i-1]+dp[i-1][w-weight[i-1]];
                if(temp>dp[i][w]) dp[i][w]=temp;
            }
        }
    }

    int bestCalorie=dp[n][cap], totalWeight=0;
    int w=cap;
    cout<< "\nFoods chosen:\n";
    for(int i=n;i>=1;i--){
        if(dp[i][w]!=dp[i-1][w]){
            cout << "  " << names[i-1] << " (" << calorie[i-1] << " cal, " << weight[i-1] << " g)\n";
            totalWeight+=weight[i-1]; w-=weight[i-1];
        }
    }

    cout<<"\n";
    cout << "Total calories = " << bestCalorie << "\n";
    cout << "Total weight = " << totalWeight << " g\n";
    cout << "--------------------------------------------\n";

    dpCal=bestCalorie; dpWeight=totalWeight;
}

//Fractional Knapsack
void fractionalKnapsack(string names[], int calorie[], int weight[], int n, int cap){
    cout << "\n=== Fractional Knapsack (Greedy) ===\n";

    string F_Names[MAX_ITEMS]; int G_calorie[MAX_ITEMS], G_weight[MAX_ITEMS];
    for(int i=0;i<n;i++){
        F_Names[i]=names[i];
        G_calorie[i]=calorie[i];
        G_weight[i]=weight[i];
    }

    sortByDensity(F_Names,G_calorie,G_weight,n);

    double remaining=cap, totalCalorie=0, totalWeightUsed=0;
    cout << "Foods chosen:\n";
    for(int i=0;i<n && remaining>0;i++){
        if(G_weight[i]<=remaining){
            cout << "  " << F_Names[i] << " (" << G_calorie[i] << " cal, " << G_weight[i] << " g)\n";
            totalCalorie+=G_calorie[i];
            totalWeightUsed+=G_weight[i];
            remaining-=G_weight[i];
        } else {
            double frac=remaining/G_weight[i];
            double gainedCal = G_calorie[i]*frac;
            cout << "  " << F_Names[i] << " (" << gainedCal << " cal, " << remaining << " g)\n";
            totalCalorie+=gainedCal;
            totalWeightUsed+=remaining;
            remaining=0;
        }
    }

    cout<<"\n";
    cout << "Total calories = " << totalCalorie << "\n";
    cout << "Total weight = " << totalWeightUsed << " g\n";
    cout << "--------------------------------------------\n";

    fracCal=(int)totalCalorie; fracWeight=(int)totalWeightUsed;
}

// Heuristic Knapsack
void heuristicKnapsack(string names[], int calorie[], int weight[], int n, int cap){

    cout << "\n=== Heuristic Knapsack ===\n";

    string h_names[MAX_ITEMS]; int h_calorie[MAX_ITEMS], h_weight[MAX_ITEMS];
    for(int i=0;i<n;i++){
        h_names[i]=names[i];
        h_calorie[i]=calorie[i];
        h_weight[i]=weight[i];
    }

    sortByDensity(h_names,h_calorie,h_weight,n);

    int totalCal=0, used=0, remaining=cap;
    cout << "Foods chosen:\n";
    for(int i=0;i<n;i++){
        if(h_weight[i]<=remaining){
            cout << "  " << h_names[i] << " (" << h_calorie[i] << " cal, " << h_weight[i] << " g)\n";
            totalCal+=h_calorie[i];
            used+=h_weight[i];
            remaining-=h_weight[i];
        }
    }

    cout<<"\n";
    cout << "Total calories = " << totalCal << "\n";
    cout << "Total weight = " << used << " g\n";
    cout << "--------------------------------------------\n";

    heurCal=totalCal; heurWeight=used;
}

//Comparison Table
void printComparisonTable(){
    cout << "\n================ Algorithm Comparison Table ================\n";
    cout << "Algorithm\tCalories\tWeight(g)\tType\n";
    cout << "------------------------------------------------------------\n";
    cout << "Brute Force\t" << bruteCal << "\t\t" << bruteWeight << "\tOptimal\n";
    cout << "DP (0/1)\t" << dpCal << "\t\t" << dpWeight << "\tOptimal\n";
    cout << "Fractional\t" << fracCal << "\t\t" << fracWeight << "\tOptimal*\n";
    cout << "Heuristic\t" << heurCal << "\t\t" << heurWeight << "\tApprox\n";
    cout << "------------------------------------------------------------\n";
}

//MAIN
int main(){
    int n=10;
    string names[MAX_ITEMS]={"Apple","Banana","Bread","Rice","Chicken","Burger","Fries","Juice","Salad","Noodles"};
    int calorie[MAX_ITEMS] = {95,105,80,200,250,500,350,120,70,220};
    int weight[MAX_ITEMS] = {80,120,50,150,180,300,220,200,90,160};
    int choice, cap;

    while(true){
        cout << "\n*** Calorie-Based Diet Optimization System ***\n";
        printItems(names,calorie,weight,n);

        cout << "\n1. Dynamic Programming\n2. Brute Force\n3. Fractional Knapsack\n4. Heuristic Knapsack\n5. Run All\n6. Exit\n";
        cout << "Enter choice: "; cin >> choice;

        if (choice == 6){
            break;
        }
        else if(choice>6) {
            cout<<"\n!!! Invalid Option !!!"<<endl;
            continue;
        }


        cout << "Enter capacity: "; cin >> cap;

        if(choice==1) dpKnapsack(names,calorie,weight,n,cap);
        else if(choice==2) bruteForceKnapsackSimple(names,calorie,weight,n,cap);
        else if(choice==3) fractionalKnapsack(names,calorie,weight,n,cap);
        else if(choice==4) heuristicKnapsack(names,calorie,weight,n,cap);
        else if(choice==5){
            dpKnapsack(names,calorie,weight,n,cap);
            bruteForceKnapsackSimple(names,calorie,weight,n,cap);
            fractionalKnapsack(names,calorie,weight,n,cap);
            heuristicKnapsack(names,calorie,weight,n,cap);
            printComparisonTable();
        }
    }
       cout << "\n!....Thank You....!\n";
    return 0;
}

