// UMBC - CMSC 341 - Fall 2023 - Proj2
#include "satnet.h"
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>

enum RANDOM {UNIFORMINT, UNIFORMREAL, NORMAL, SHUFFLE};
class Random {
public:
    Random(int min, int max, RANDOM type=UNIFORMINT, int mean=50, int stdev=20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL){
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = std::mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor
            m_normdist = std::normal_distribution<>(mean,stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_unidist = std::uniform_int_distribution<>(min,max);
        }
        else if (type == UNIFORMREAL) { //the case of UNIFORMREAL to generate real numbers
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_uniReal = std::uniform_real_distribution<double>((double)min,(double)max);
        }
        else { //the case of SHUFFLE to generate every number only once
            m_generator = std::mt19937(m_device());
        }
    }
    void setSeed(int seedNum){
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = std::mt19937(seedNum);
    }

    void getShuffle(vector<int> & array){
        // the user program creates the vector param and passes here
        // here we populate the vector using m_min and m_max
        for (int i = m_min; i<=m_max; i++){
            array.push_back(i);
        }
        shuffle(array.begin(),array.end(),m_generator);
    }

    void getShuffle(int array[]){
        // the param array must be of the size (m_max-m_min+1)
        // the user program creates the array and pass it here
        vector<int> temp;
        for (int i = m_min; i<=m_max; i++){
            temp.push_back(i);
        }
        std::shuffle(temp.begin(), temp.end(), m_generator);
        vector<int>::iterator it;
        int i = 0;
        for (it=temp.begin(); it != temp.end(); it++){
            array[i] = *it;
            i++;
        }
    }

    int getRandNum(){
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if(m_type == NORMAL){
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while(result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT){
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum(){
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = std::floor(result*100.0)/100.0;
        return result;
    }

    private:
    int m_min;
    int m_max;
    RANDOM m_type;
    std::random_device m_device;
    std::mt19937 m_generator;
    std::normal_distribution<> m_normdist;//normal distribution
    std::uniform_int_distribution<> m_unidist;//integer uniform distribution
    std::uniform_real_distribution<double> m_uniReal;//real uniform distribution
};

class Tester{
    public:
    double sampleTimeMeasurement(SatNet & aNet, int tempArray[], int arraySize);

    bool insertionNormal(SatNet test, Sat one, Sat two, Sat three){
        cout << endl << endl << "Following is the test message for testing the SatNest Insert function(Normal case):\n" << endl;
        test.insert(one);
        test.insert(two);
        test.insert(three);
        return (test.findSatellite(one.getID()) and test.findSatellite(two.getID()) and test.findSatellite(three.getID()));
    }

    bool insertionError(SatNet test, Sat one){
        cout << endl << endl << "Following is the test message for testing the SatNest Insert function(Error case):\n" << endl;
        test.insert(one);
        return test.findSatellite(one.getID());
    }

    bool insertionEdge(SatNet test){
        cout << endl << endl << "Following is the test message for testing the SatNest Insert function(Edge case):\n" << endl;
        Sat one(MINID, MI208, I53);
        Sat two(MAXID, MI208, I53);
        test.insert(one);
        test.insert(two);
        return (test.findSatellite(one.getID()) and test.findSatellite(two.getID()));
    }

    bool balancedTree(){
        cout << endl << endl << "Following is the test message for testing whether SatNet keeps AVL balanced after 300 inserts:\n" << endl;
        Random idGen(MINID,MAXID);
        Random inclinGen(0,3);  // there are 4 inclination
        Random altGen(0,3);     // there are 4 altitudes
        SatNet test;
        int size = 300;
        int id = 0;
        for(int i=0;i<size;i++){
            id = idGen.getRandNum();
            Sat satellite(id,
                    static_cast<ALT>(altGen.getRandNum()),
                    static_cast<INCLIN>(inclinGen.getRandNum()));
            test.insert(satellite);
        }

        //test.dumpTree();
        return balancedTreeHelper(test.m_root);
    }

    //helper for balanceTree tests
    bool balancedTreeHelper(Sat* root){
        if(root == nullptr){
            //cout << "made it" << endl;
            return true;
        }
        int heightLeft;
        int heightRight;
        if(root -> getLeft() != nullptr){
            heightLeft = root -> getLeft() -> getHeight();
        }
        else{
            heightLeft = -1;
        }
        if(root -> getRight() != nullptr){
            heightRight = root -> getRight() -> getHeight();
        }
        else{
            heightRight = -1;
        }

        int heightDiff = heightLeft - heightRight;
        //cout << heightLeft << " - " << heightRight << " = " << heightDiff << endl;
        if(heightDiff > 1 or heightDiff < -1){
            return false;
        }
        bool balanced = (balancedTreeHelper(root -> getLeft()));
        //cout << "u did" << endl;

        balanced =  balanced and balancedTreeHelper(root -> getRight());
        //cout << "u did" << endl;
        return balanced;
    }

    bool BSTproperty(){
        cout << endl << endl << "Following is the test message for testing whether SatNet keeps BST property after 300 inserts:\n" << endl;
        Random idGen(MINID,MAXID);
        Random inclinGen(0,3);  // there are 4 inclination
        Random altGen(0,3);     // there are 4 altitudes
        SatNet test;
        int size = 300;
        vector<int> satellites;
        int id = 0;
        for(int i=0;i<size;i++){
            id = idGen.getRandNum();
            Sat satellite(id,
                    static_cast<ALT>(altGen.getRandNum()),
                    static_cast<INCLIN>(inclinGen.getRandNum()));
            test.insert(satellite);
        }

        BSTpropertyHelper(satellites, test.m_root);
        unsigned int vecSize = satellites.size();

        for(unsigned int i = 0; i < vecSize; i++){
            if(satellites[i] < satellites[i - 1]){
                return false;
            }
        }
        return true;
    }

    //helper for bstproperty testing
    void BSTpropertyHelper(vector<int> satellites, Sat* root){
        if(root == nullptr){
            return;
        }
            BSTpropertyHelper(satellites, root -> getLeft());
            satellites.push_back(root -> getID());
            BSTpropertyHelper(satellites, root -> getRight());
        }

    bool removeNormal(){
        cout << endl << endl << "Following is the test message for testing the SatNest remove function(Normal case):\n" << endl;
        SatNet test;
        Sat one(12345, MI208, I53);
        Sat two(67890, MI340, I70);
        Sat three(33333, MI215, I97);
        test.insert(one);
        test.insert(two);
        test.insert(three);
        test.remove(one.getID());
        return (test.findSatellite(one.getID()));
    }

    bool removeEdge(){
        cout << endl << endl << "Following is the test message for testing the SatNest remove function(Edge case):\n" << endl;
        SatNet test;
        Sat one(33333, MI208, I53);
        test.insert(one);
        test.remove(33333);
        return (test.findSatellite(33333));
    }

    bool removeBalancedTree(){
        cout << endl << endl << "Following is the test message for testing whether SatNet keeps AVL balanced after 150 removals:\n" << endl;
        
        Random idGen(MINID,MAXID);
        Random inclinGen(0,3);  // there are 4 inclination
        Random altGen(0,3);     // there are 4 altitudes
        SatNet test;
        int size = 300;
        int tempIDs[301] = {0};
        int id = 0;
        for(int i=0;i<size;i++){
            id = idGen.getRandNum();
            tempIDs[i] = id;
            Sat satellite(id,
                    static_cast<ALT>(altGen.getRandNum()),
                    static_cast<INCLIN>(inclinGen.getRandNum()));
            test.insert(satellite);
        }

        for(int i = 0; i < 85; i++){
            test.remove(tempIDs[i]);
            cout << i+1 << ". " << tempIDs[i] << " removed" << endl;
        }
        cout << tempIDs[85];
        return balancedTreeHelper(test.m_root);
    }

    bool removeBSTproperty(){
        cout << endl << endl << "Following is the test message for testing whether SatNet keeps BST property after 150 removals:\n" << endl;
        Random idGen(MINID,MAXID);
        Random inclinGen(0,3);  // there are 4 inclination
        Random altGen(0,3);     // there are 4 altitudes
        SatNet test;
        int size = 300;
        vector<int> satellites;
        int tempIDs[301] = {0};
        int id = 0;
        for(int i=0;i<size;i++){
            id = idGen.getRandNum();
            tempIDs[i] = id;
            Sat satellite(id,
                    static_cast<ALT>(altGen.getRandNum()),
                    static_cast<INCLIN>(inclinGen.getRandNum()));
            test.insert(satellite);
        }

        cout << "here?" << endl;

        for(int i = 0; i < 150; i++){
            test.remove(tempIDs[i]);
            cout << i+1 << ". " << tempIDs[i] << " removed" << endl;
        }

        cout << "removed" << endl;

        BSTpropertyHelper(satellites, test.m_root);
        unsigned int vecSize = satellites.size();

        for(unsigned int i = 0; i < vecSize; i++){
            if(satellites[i] < satellites[i - 1]){
                return false;
            }
        }
        return true;
    }

    bool removeDeorbiteFunction();
    bool countSatelliteFunction();
    bool findSatelliteFunction();
    bool assignmentOperatorNormal();
    bool assignmentOperatorError();
    bool removeTime();
    bool insertTime();
};
int main()
{
    Tester tester;
    Random idGen(MINID,MAXID);
    Random inclinGen(0,3);  // there are 4 inclination
    Random altGen(0,3);     // there are 4 altitudes
    SatNet test1;
    Sat sat1(12345, MI208, I53);
    Sat sat2(67890, MI340, I70);
    Sat sat3(33333, MI215, I97);
    Sat sat4;

    if(tester.insertionNormal(test1, sat1, sat2, sat3)){
        cout << "Test msg: SatNet insert function test for normal case passed!\n" << endl;
    }
    else{
        cout << "Test msg: SatNet insert function test for normal case failed!\n" << endl;
    }

    if(!tester.insertionError(test1, sat4)){
        cout << "Test msg: SatNet insert function test for Error case passed!\n" << endl;
    }
    else{
        cout << "Test msg: SatNet insert function test for Error case failed!\n" << endl;
    }

    if(tester.insertionEdge(test1)){
        cout << "Test msg: SatNet insert function test for Edge case passed!\n" << endl;
    }
    else{
        cout << "Test msg: SatNet insert function test for Edge case failed!\n" << endl;
    }
    
    if(tester.balancedTree()){
        cout << "Test msg: SatNet test for balanced tree after 300 inserts passed!\n" << endl;
    }
    else{
        cout << "Test msg: SatNet test for balanced tree after 300 inserts failed!\n" << endl;
    }

    if(tester.BSTproperty()){
        cout << "Test msg: SatNet test for BST property after 300 inserts passed!\n" << endl;
    }
    else{
        cout << "Test msg: SatNet test for BST property after 300 inserts failed!\n" << endl;
    }

    if(!tester.removeNormal()){
        cout << "Test msg: SatNet remove function test for normal case passed!\n" << endl;
    }
    else{
        cout << "Test msg: SatNet remove function test for normal case failed!\n" << endl;
    }

    if(!tester.removeEdge()){
        cout << "Test msg: SatNet remove function test for edge case passed!\n" << endl;
    }
    else{
        cout << "Test msg: SatNet remove function test for edge case failed!\n" << endl;
    }


    if(tester.removeBalancedTree()){
        cout << "Test msg: SatNet test for balanced tree after 150 removals passed!\n" << endl;
    }
    else{
        cout << "Test msg: SatNet test for balanced tree after 150 removals failed!\n" << endl;
    }

    if(tester.removeBSTproperty()){
        cout << "Test msg: SatNet test for BST property after 300 inserts passed!\n" << endl;
    }
    else{
        cout << "Test msg: SatNet test for BST property after 300 inserts failed!\n" << endl;
    }





}
