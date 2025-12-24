#include <iostream>
#include <unordered_map>
#include <queue>
#include <stack>
#include <vector>
#include <string>

using namespace std;

struct SensorNode {
    float temperature;
    SensorNode* next;
    SensorNode(float t) {
        temperature = t;
        next = NULL;
    }
};

unordered_map<string, SensorNode*> citySensors;
unordered_map<string, vector<string>> cityGraph;
queue<string> alertQueue;
stack<string> updateStack;

void addSensor(string city, float temp) {
    SensorNode* n = new SensorNode(temp);
    n->next = citySensors[city];
    citySensors[city] = n;
    updateStack.push("Updated sensor data for " + city);
}

void showSensors(string city) {
    if (citySensors.find(city) == citySensors.end()) {
        cout << "No data available\n";
        return;
    }
    SensorNode* t = citySensors[city];
    cout << "Temperatures: ";
    while (t != NULL) {
        cout << t->temperature << " ";
        t = t->next;
    }
    cout << endl;
}

void addAlert(string msg) {
    alertQueue.push(msg);
    updateStack.push("Alert added");
}

void processAlert() {
    if (alertQueue.empty()) {
        cout << "No alerts\n";
        return;
    }
    cout << "Alert: " << alertQueue.front() << endl;
    alertQueue.pop();
}

void lastUpdate() {
    if (updateStack.empty()) {
        cout << "No updates\n";
        return;
    }
    cout << updateStack.top() << endl;
}

void connectCity(string a, string b) {
    cityGraph[a].push_back(b);
    cityGraph[b].push_back(a);
}

void showGraph() {
    for (auto x : cityGraph) {
        cout << x.first << " -> ";
        for (string y : x.second) {
            cout << y << " ";
        }
        cout << endl;
    }
}

int main() {
    int ch;
    string city, city2, msg;
    float temp;

    do {
        cout << "\n1.Add Sensor\n2.Show Sensors\n3.Add Alert\n4.Process Alert\n5.Last Update\n6.Connect Cities\n7.Show Graph\n0.Exit\n";
        cin >> ch;

        if (ch == 1) {
            cin >> city >> temp;
            addSensor(city, temp);
        }
        else if (ch == 2) {
            cin >> city;
            showSensors(city);
        }
        else if (ch == 3) {
            cin.ignore();
            getline(cin, msg);
            addAlert(msg);
        }
        else if (ch == 4) {
            processAlert();
        }
        else if (ch == 5) {
            lastUpdate();
        }
        else if (ch == 6) {
            cin >> city >> city2;
            connectCity(city, city2);
        }
        else if (ch == 7) {
            showGraph();
        }

    } while (ch != 0);

    return 0;
}
