// UMBC - CMSC 341 - Fall 2023 - Proj2
#include "satnet.h"
SatNet::SatNet(){
m_root = nullptr;
}

SatNet::~SatNet(){
    clear();
}

void SatNet::insert(const Sat& satellite){
    if(satellite.getID() >= MINID and satellite.getID() <= MAXID){
        m_root = BSTinsert(m_root, satellite);
    }
}

int SatNet::getHeight(Sat* root){
    if(root == nullptr){
        return -1;
    }
    return root -> getHeight();
}

Sat* SatNet::BSTinsert(Sat* root, const Sat& satellite){
    if(root == nullptr){
        return new Sat(satellite);
    }

    if(satellite.getID() > (root -> getID())){
        root -> setRight(BSTinsert(root -> getRight(), satellite));

    }
    else if(satellite.getID() < (root ->getID())){
        root -> setLeft(BSTinsert(root -> getLeft(), satellite));

    }
    root->setHeight(1 + max(getHeight(root -> getLeft()), getHeight(root -> getRight())));

    return treeBalance(root, satellite);
}

Sat* SatNet::treeBalance(Sat* root, const Sat& satellite){
    int heightDiff = getHeight(root -> getLeft()) - getHeight(root -> getRight());

    if(heightDiff > 1){
        // Left-Left Case
        if(satellite.getID() < (root -> getLeft()->getID())){
            return rightRotate(root);
        }
        // Left-Right Case
        if(satellite.getID() > (root -> getLeft() -> getID())){
            root->setLeft(leftRotate(root -> getLeft()));
            return rightRotate(root);
        }
    }
    if(heightDiff < -1){
        // Right-Right Case
        if(satellite.getID() > root->getRight()->getID()){
            return leftRotate(root);
        }
        // Right-Left Case
        if(satellite.getID() < root->getRight()->getID()){
            root->setRight(rightRotate(root->getRight()));
            return leftRotate(root);
        }
    }
    return root;
}

int SatNet::getBalance(Sat* satellite){
    if (satellite == nullptr) {
        return 0;
    }
    return (getHeight(satellite->getLeft()) - getHeight(satellite->getRight()));
}

Sat* SatNet::rightRotate(Sat* root){
    Sat* temp = root -> getLeft();
    root -> setLeft(temp -> getRight());
    temp -> setRight(root);
    root -> setHeight(1 + max(getHeight(root -> getLeft()), getHeight(root -> getRight())));
    temp -> setHeight(1 + max(getHeight(temp -> getLeft()), getHeight(temp -> getRight())));
    return temp;
}

Sat* SatNet::leftRotate(Sat* root){
    Sat* temp = root -> getRight();
    root -> setRight(temp -> getLeft());
    temp -> setLeft(root);
    root -> setHeight(1 + max(getHeight(root -> getLeft()), getHeight(root -> getRight())));
    temp -> setHeight(1 + max(getHeight(temp -> getLeft()), getHeight(temp -> getRight())));
    return temp;
}

void SatNet::clear(){
    clearTraverse(m_root);
    m_root = nullptr;
}

void SatNet::clearTraverse(Sat* root){
    if(root == nullptr){
        return;
    }
    clearTraverse(root -> getLeft());
    clearTraverse(root -> getRight());
    root -> setLeft(nullptr);
    root -> setRight(nullptr);
    delete root;
    
}

void SatNet::remove(int id) {
    m_root = removeRecursive(m_root, id);
}

Sat* SatNet::removeRecursive(Sat* root, int id) {
    if (root == nullptr) {
        return root; // The satellite with the specified ID is not found.
    }

    // If the ID to be removed is smaller than the root's ID, it lies in the left subtree.
    if (id < root->getID()) {
        root->setLeft(removeRecursive(root->getLeft(), id));
    }
    // If the ID to be removed is larger than the root's ID, it lies in the right subtree.
    else if (id > root->getID()) {
        root->setRight(removeRecursive(root->getRight(), id));
    }
    // If the ID matches the root's ID, this is the node to be deleted.
    else {
        // Node with only one child or no child
        if (root->getLeft() == nullptr) {
            Sat* temp = root->getRight();
            delete root;
            return temp;
        } else if (root->getRight() == nullptr) {
            Sat* temp = root->getLeft();
            delete root;
            return temp;
        }

        // Node with two children: Get the inorder successor (smallest in the right subtree)
        Sat* temp = minValueNode(root->getRight());

        // Copy the inorder successor's content to this node
        root->setID(temp->getID());
        root->setRight(removeRecursive(root->getRight(), temp->getID()));
    }

    // Update the height of the current node
    root->setHeight(1 + max(getHeight(root->getLeft()), getHeight(root->getRight())));

    // Get the balance factor for this node
    int balance = getBalance(root);

    // Perform rotations to balance the tree
    // Left Heavy
    if (balance > 1) {
        // Left-Left Case
        if (getBalance(root->getLeft()) >= 0) {
            return rightRotate(root);
        }
        // Left-Right Case
        if (getBalance(root->getLeft()) < 0) {
            root->setLeft(leftRotate(root->getLeft()));
            return rightRotate(root);
        }
    }
    // Right Heavy
    if (balance < -1) {
        // Right-Right Case
        if (getBalance(root->getRight()) <= 0) {
            return leftRotate(root);
        }
        // Right-Left Case
        if (getBalance(root->getRight()) > 0) {
            root->setRight(rightRotate(root->getRight()));
            return leftRotate(root);
        }
    }

    return root;
}

Sat* SatNet::minValueNode(Sat* node) {
    Sat* current = node;
    while (current->getLeft() != nullptr) {
        current = current->getLeft();
    }
    return current;
}



void SatNet::dumpTree() const{
    dump(m_root);
}

void SatNet::dump(Sat* satellite) const{
    if(satellite != nullptr){
        cout << "(";
        dump(satellite->m_left);//first visit the left child
        cout << satellite->m_id << ":" << satellite->m_height;//second visit the node itself
        dump(satellite->m_right);//third visit the right child
        cout << ")";
    }
}

void SatNet::listSatellites() const{
    listHelper(m_root);
}

void SatNet::listHelper(Sat* satellite) const{
    if(satellite != nullptr){
        listHelper(satellite -> getLeft());
        cout << satellite -> getID() << ": " << satellite ->getInclinStr()
    << ": " << satellite -> getAltStr() << endl;
        listHelper(satellite -> getRight());
    }
}

bool SatNet::setState(int id, STATE state){
    Sat* temp = m_root;
    while(temp != nullptr){
        if(temp -> getID() == id){
            temp -> setState(state);
            return true;
        }
        else if(temp -> getID() > id){
            temp = temp -> getLeft();
        }
        else{
            temp = temp -> getRight();
        }

    }
    return false;
}

void SatNet::removeDeorbited(){
    m_root = removeDeorbitedHelper(m_root);    
}
Sat* SatNet::removeDeorbitedHelper(Sat* root){
    if(root == nullptr){
        return nullptr; 
    }
    root -> setLeft(removeDeorbitedHelper(root -> getLeft()));
    root -> setRight(removeDeorbitedHelper(root -> getRight()));
    if(root -> getState() == DEORBITED){
        return removeHelper(root, root -> getID());
    }
    return root;
}

bool SatNet::findSatellite(int id) const{
    if(m_root == nullptr){
        return false;
    }
    Sat* temp = m_root;
    while(temp != nullptr){
        if(id == temp -> getID()){
            return true;
        }
        else if(temp -> getID() > id){
            temp = temp -> getLeft();
        }
        else{
            temp = temp -> getRight();
        }

    }
    return false;
}

const SatNet & SatNet::operator=(const SatNet & rhs){
    if(this != &rhs){
    clear();
    m_root = copyHelper(rhs.m_root);
    }

    return *this;
}

Sat* SatNet::copyHelper(Sat* satellite){
    if(satellite == nullptr){
        return nullptr;
    }
    Sat* temp = new Sat(*satellite);
    temp->setLeft(copyHelper(satellite -> getLeft()));
    temp->setRight(copyHelper(satellite -> getRight()));

    return temp;
}

int SatNet::countSatellites(INCLIN degree) const{
    return countDegree(m_root, degree);
}

int SatNet::countDegree(Sat* root, INCLIN degree) const{
    int count = 0;
    if(root == nullptr){
        return count;
    }

    if(root -> getInclin() == degree){
        count++;
    }
    count += countDegree(root -> getLeft(), degree);
    count += countDegree(root -> getRight(), degree);

    return count;
}





