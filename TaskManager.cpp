#include <iostream>
#include <vector>
#include <map>
using std::vector;
using std::cout;
using std::cin;
using std::endl;
using std::map;

struct Result {
    int bestUserId;
    int bestTaskId;
    int bestPriority;
};

class TaskManager
{
    public:
        // [userId, taskId, priority]
        vector<vector<int>> usersAndTasks;

        // constructor
        TaskManager(vector<vector<int>>& tasks) {
            usersAndTasks=tasks;
        }

        // adds a task with the specified taskId and priority to the user with userId
        // It is guaranteed that taskId DOES NOT exist in the system.
        void add(int userId, int taskId, int priority) {
            if(doesTaskIdExist(taskId) != -1){
                return;
            }
            usersAndTasks.push_back({userId, taskId, priority});
        }

        // updates the priority of the existing taskId to newPriority
        // It is guaranteed that taskId DOES exists in the system.
        void edit(int taskId, int newPriority) {
            int taskIdRow = doesTaskIdExist(taskId);
            if(taskIdRow == -1){
                return;
            }
            usersAndTasks[taskIdRow][2] = newPriority;

        }

        // removes the task identified by taskId from the system
        // It is guaranteed that taskId exists in the system.
        void rmv(int taskId) {
            int taskIdRow = doesTaskIdExist(taskId);
            if(taskIdRow == -1){
                return;
            }
            usersAndTasks.erase(usersAndTasks.begin() + taskIdRow);

        }

        // executes the task with the highest priority across all users.
        // If there are multiple tasks with the same highest priority, execute the one with the highest taskId.
        // After executing, the taskId is removed from the system. Return the userId associated with the executed task.
        // If no tasks are available, return -1
        int execTop() {
            Result userInfo = findHighestPriorety();
            if(userInfo.bestTaskId == -1){
                return -1;
            }

            // task id
//            int hpIndex = getIndex(highestPrioretyTaskId);
//            if (hpIndex == -1) return -1;
//
//            int userID = usersAndTasks[hpIndex][0];
            rmv(userInfo.bestTaskId);

            return userInfo.bestUserId;

        }

    protected:
        int getIndex(int userId){
            for(int i = 0; i<usersAndTasks.size();i++){
                if(usersAndTasks[i][1]==userId){
                    //cout<<"user row: "<<i<<endl;
                    return i;
                }
            }
            return -1;
        }

        Result findHighestPriorety(){
            Result res{ -1, -1, -1 };

            for (size_t r = 0; r < usersAndTasks.size(); ++r) {
                int currentUserId   = usersAndTasks[r][0];
                int currentTaskId   = usersAndTasks[r][1];
                int currentPriority = usersAndTasks[r][2];

                if (currentPriority > res.bestPriority ||
                    (currentPriority == res.bestPriority && currentTaskId > res.bestTaskId)) {
                    res.bestPriority = currentPriority;
                    res.bestTaskId   = currentTaskId;
                    res.bestUserId   = currentUserId;
                }
            }

            return res;

        }

        int doesTaskIdExist(int taskId){
            int position = -1;
            int numRows = usersAndTasks.size();
            int numCols = usersAndTasks[0].size();

            for(int currentRow = 0; currentRow<numRows;currentRow++){
                if(taskId == usersAndTasks[currentRow][1]){
                    position = currentRow;
                    break;
                }
            }

            // return -1 if not found, else return row
            return position;
        }
};


int main() {

    //vector<vector<int>> vTaskManUsers = {{1,101,10},{2,102,20},{3,103,15}};
    vector<vector<int>> vTaskManUsers = {{3,12,11},{6,3,46},{2,1,46},{5,23,21}};
    cout<<"creating initial users w/ tasks"<<endl;

    TaskManager users(vTaskManUsers);
    //cout<<"rows "<<users.usersAndTasks.size()<<endl;
    //users.add(4,104,5);
    //cout<<"rows "<<users.usersAndTasks.size()<<endl;
    //users.edit(102,8);
    cout<<users.execTop()<<endl;
    //users.rmv(101);
    //users.add(5,105,15);
    //cout<<users.execTop()<<endl;



    return 0;
}
