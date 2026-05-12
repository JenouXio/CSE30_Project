#include <Application.h>
#include <fstream>
#include <sstream>

using namespace bobcat;
using namespace std;

void Application::initData() {
    fstream file;

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            times[i][j] = 0;
            costs[i][j] = 0;
        }
    }

    // read vertices from file
    file.open("./data/vertices.csv", ios::in);
    if (file.is_open()) {
        string line;
        
        while(getline(file, line)) {
            if (line != "") {
                cities.append(new Vertex(line));
            }
        }

        file.close();
    }

    // add vertices to graph
    for (int i = 0; i < cities.size(); i++) {
        g.addVertex(cities[i]);
    }
    
    // read edges from file and add them as edges to the graph
    file.open("./data/edges.csv", ios::in);
    if (file.is_open()) {
        string line;
        
        while(getline(file, line)) {
            stringstream ss(line);
            string from, to, time, cost;

            getline(ss, from, ',');
            getline(ss, to, ',');
            getline(ss, time, ',');
            getline(ss, cost, ',');

            int fromIndex = stoi(from);
            int toIndex = stoi(to);
            int flightTime = stoi(time);
            int flightCost = stoi(cost);

            times[fromIndex][toIndex] = flightTime;
            times[toIndex][fromIndex] = flightTime;

            costs[fromIndex][toIndex] = flightCost;
            costs[toIndex][fromIndex] = flightCost;


            g.addEdge(cities[fromIndex], cities[toIndex], flightTime);
            // g.addEdge(cities[stoi(from)], cities[stoi(to)], stoi(time));
        }

        file.close();
    }
}

void Application::initInterface() {
    window = new Window(25, 75, 450, 500, "Simple Navigation Project");

    fromDropdown = new Dropdown(25, 25, 400, 25, "Origin");
    toDropdown = new Dropdown(25, 75, 400, 25, "Destination");
    preferenceDropdown = new Dropdown(25, 125, 400, 25, "Preference");
    
    preferenceDropdown->add("Cheapest Price");
    preferenceDropdown->add("Shortest Travel Time");
    preferenceDropdown->add("Least Number of Stops");

    for (int i = 0; i < cities.size(); i++) {
        fromDropdown->add(cities[i]->data);
        toDropdown->add(cities[i]->data);
    }

    searchButton = new Button(25, 175, 400, 25, "Search");

    resultScrollArea = new Fl_Scroll(25, 225, 400, 225, "Results");
    resultScrollArea->align(FL_ALIGN_TOP_LEFT);
    resultScrollArea->box(FL_THIN_UP_BOX);

    // register events
    ON_CLICK(searchButton, Application::onClick);

    window->show();
}

void Application::onClick(bobcat::Widget* sender) {
    if (sender == searchButton) {

        resultScrollArea->clear();

        int fromIndex = fromDropdown->value();
        int toIndex = toDropdown->value();
        int preferenceIndex = preferenceDropdown->value();

        if (fromIndex < 0 || toIndex < 0 || preferenceIndex < 0) {
            resultScrollArea->add(
                new TextBox(40, resultScrollArea->y() + 10, 350, 25, "Select options:")
            );

            window->redraw();
            return;
        }

        if (fromIndex == toIndex) {
            resultScrollArea->add(
                new TextBox(40, resultScrollArea->y() + 10, 350, 25, "Origin and Destination cannot be the same:")
            );

            window->redraw();
            return;
        }

        string preference = preferenceDropdown->text();

        for (int i = 0; i < g.vertices.size(); i++) {
            Vertex* current = g.vertices[i];

            for (int j = 0; j < current->edgeList.size(); j++) {
                Edge* edge = current->edgeList[j];
                
                int neighborIndex = -1;

                for (int k = 0; k < cities.size(); k++) {
                    if (cities[k] == edge->to) {
                        neighborIndex = k;
                    }
                }

                if (neighborIndex != -1) {
                    if (preference == "Cheapest Price") {
                        edge->weight = costs[i][neighborIndex];
                    } else if (preference == "Shortest Travel Time") {
                        edge->weight = times[i][neighborIndex];
                    } else {
                        edge->weight = 1;
                    }
                }
            }
        }

        Waypoint* path = nullptr;
        
        if (preference == "Least Number of Stops") {
            path = g.bfs(cities[fromIndex], cities[toIndex]);
        } else {
            path = g.ucs(cities[fromIndex], cities[toIndex]);
        }

        if (path) {
        cout << "Found path" << endl;
        int totalTime = 0;
        int totalCost = 0;
        int flights = 0;
        Waypoint* temp = path;
        while (temp != nullptr && temp->parent != nullptr) {
            int from = -1;
            int to = -1;
            for (int i = 0; i < cities.size(); i++) {
                if (cities[i] == temp->parent->vertex) {
                    from = i;
                }
                if (cities[i] == temp->vertex) {
                    to = i;
                }
            }
            if (from != -1 && to != -1) {
                totalTime += times[from][to];
                totalCost += costs[from][to];
                flights++;
            }
            temp = temp->parent;
        }
        int stops = flights - 1;
        if (stops < 0) {
            stops = 0;
        }
        
        Stack<Waypoint*> routeStack;
        temp = path;
        while (temp != nullptr) {
            routeStack.push(temp);
            temp = temp->parent;
        }
        int y = resultScrollArea->y() + 10;
        resultScrollArea->add(new TextBox(40, y, 350, 25, "Itinerary:"));
        y+= 35;
        while (!routeStack.isEmpty()) {
            Waypoint* current = routeStack.pop();
            resultScrollArea->add(new TextBox(60, y, 330, 25, current->vertex->data));
            y += 35;
        }
        y += 10;
        resultScrollArea->add(new TextBox(40, y, 350, 25, "Total Cost: $" + to_string(totalCost)));
        y += 35;
        resultScrollArea->add(new TextBox(40, y, 350, 25, "Total Travel Time: " + to_string(totalTime) + " hours"));
        y += 35;
        resultScrollArea->add(new TextBox(40, y, 350, 25, "Number of Stops: " + to_string(stops)));
        window->redraw();
        } else {
            resultScrollArea->add(
                new TextBox(40, resultScrollArea->y() + 10, 350, 25, "There is no path.")
            );
            window->redraw();
        }
    }
}

Application::Application() {
    initData();
    initInterface();
}
