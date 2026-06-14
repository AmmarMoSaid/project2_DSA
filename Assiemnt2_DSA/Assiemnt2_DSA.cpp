#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ============================================
int getPriorityValue(const string& cond) {
    if (cond == "critical") return 3;
    if (cond == "urgent")   return 2; 
    return 1; // Normal
}
class Patient {
public:
    string Name;
    int Age;
    string Condition;
    int Priority;

    Patient(string name, int age, string cond) {
        Name = name;
        Age = age;
        Condition = cond;
        Priority = getPriorityValue(cond);
    }
};

// ============================================
class PriorityQueue {
private:
    vector<Patient> heap;
    int getParent(int i) { return (i - 1) / 2; }
    int getLeftChild(int i) { return 2 * i + 1; }
    int getRightChild(int i) { return 2 * i + 2; }

    //
    void swapPatients(int i, int j) {
        swap(heap[i], heap[j]);
    }
 void maxHeapify(int i) {
        int largest = i;
        int left = getLeftChild(i);
        int right = getRightChild(i);

        if (left < heap.size() && heap[left].Priority > heap[largest].Priority)
            largest = left;
        if (right < heap.size() && heap[right].Priority > heap[largest].Priority)
            largest = right;

        if (largest != i) {
            swapPatients(i, largest);
            maxHeapify(largest);
        }
    }
    void heapifyUp(int i) {
        while (i > 0 && heap[getParent(i)].Priority < heap[i].Priority) {
            swapPatients(i, getParent(i));//swap values
            i = getParent(i);
        }
    }

public:
    // 1.
    void add_patient(string name, int age, string cond) {
        Patient newPatient(name, age, cond);
        heap.push_back(newPatient);
        heapifyUp(heap.size() - 1);
        cout << "Patient " << name << " added to the queue." << endl;
    }

    // 2.
    void process_patient() {
        if (heap.empty()) {
            cout << "Queue is empty. No patients to process." << endl;
            return;
        }

        Patient top = heap[0];
        cout << "Processing patient..." << endl;
        cout << "Processing patient: " << top.Name << " (Priority: " << top.Priority << ")" << endl;
        //
        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty()) {//
            maxHeapify(0);
        }
        display_queue();
    }

    // 3. 
    void update_patient(string name, string newCond) {
        for (int i = 0; i < heap.size(); i++) {
            if (heap[i].Name == name) {
                int oldPriority = heap[i].Priority;
                int newPriority = getPriorityValue(newCond);

                if (oldPriority == newPriority) {
                    cout << "Patient " << name << " already has the same priority. No changes made." << endl; 
                        return ;
                }

                heap[i].Condition = newCond;
                heap[i].Priority = newPriority;

                // 
                if (newPriority > oldPriority)
                    heapifyUp(i);
                else
                    maxHeapify(i);

                cout << "Priority/Condition of patient " << name << " updated to " << newCond << endl;
                return;
            }
        }
        cout << "Patient " << name << " not found." << endl;
        display_queue();
    }

    // 4. 
    void display_queue() {
        if (heap.empty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Current Patients in the Queue:" << endl;
        for (int i = 0; i < heap.size();i++) {
                cout << "Name: " << heap[i].Name << ", Age: " << heap[i].Age
                    << ", Condition: " << heap[i].Condition << ", Priority: " << heap[i].Priority << endl;
            }
    }
    // 5.
    int queue_size() {
        return heap.size();
    }
    // 6.
    string frontName() {
        if (heap.empty()) {
            return("!!!!!!!!!!!!!!!!!!!!!!\nError: Queue is empty!");
        }
        display_queue();
        return heap[0].Name;
    }
};

int main() {
    PriorityQueue pq;
    cout << "Front Patient Name: " << pq.frontName() << endl;
    pq.add_patient("Ahmed", 35, "critical");
    pq.add_patient("Mazen", 45, "urgent");
    pq.add_patient("Omar", 25, "normal");

    cout << "Front Patient Name: " << pq.frontName() << endl;
    
    pq.display_queue();
    pq.process_patient();
    pq.display_queue();

    pq.update_patient("Omar", "urgent");
    cout << "Queue size: " << pq.queue_size() << endl;

    return 0;
}