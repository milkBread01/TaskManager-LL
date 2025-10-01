#include <iostream>
//struct ListNode {
// *     int val;
// *     ListNode *next;
// *     ListNode() : val(0), next(nullptr) {}
// *     ListNode(int x) : val(x), next(nullptr) {}
// *     ListNode(int x, ListNode *next) : val(x), next(next) {}
// * };

using std::cout;
using std::cin;
using std::endl;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {


    }
};



int main() {

    ListNode* l1 = new ListNode(2);
    l1-> next = new ListNode(4);
    l1-> next-> next = new ListNode(3);

    ListNode* l2 = new ListNode(5);
    l2-> next = new ListNode(6);
    l2-> next-> next = new ListNode(4);

    Solution addSol;

    ListNode* result = addSol.addTwoNumbers(l1, l2);

    // print result
    cout<<"Result "<<endl;
    ListNode* current = result;
    while(current != nullptr) {
        cout<<current->val<<endl;
        current=current->next;
    }


}



//Input: l1 = [2,4,3], l2 = [5,6,4]
//Output: [7,0,8]
//Explanation: 342 + 465 = 807.
/*
    reverse inputs and make single integer
    add numbers
    reverse number making linked list
*/




