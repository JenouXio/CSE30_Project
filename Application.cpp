#include <Application.h>
#include <fstream>
#include <sstream>

using namespace bobcat;
using namespace std;

void Application::initData() {
    fstream file;

    // read vertices from file
    file.open("./data/vertices.csv", ios::in);
    if (file.is_open()) {
        string line;
        
        while(getline(file, line)) {
            cities.append(new Vertex(line));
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

            g.addEdge(cities[stoi(from)], cities[stoi(to)], stoi(time));
        }

        file.close();
    }
}

void Application::initInterface() {
    window = new Window(25, 75, 400, 400, "Simple Navigation Project");

    fromDropdown = new Dropdown(25, 25, 350, 25, "Origin");
    toDropdown = new Dropdown(25, 75, 350, 25, "Destination");

    for (int i = 0; i < cities.size(); i++) {
        fromDropdown->add(cities[i]->data);
        toDropdown->add(cities[i]->data);
    }

    searchButton = new Button(25, 125, 350, 25, "Search");

    resultScrollArea = new Fl_Scroll(25, 175, 350, 200, "Results");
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

        // run search algorithm
        Waypoint* path = g.ucs(cities[fromIndex], cities[toIndex]);

        if (path) {
            cout << "Found path" << endl;
            int y = resultScrollArea->y() + 10;

            Waypoint* temp = path;

            while(temp != nullptr) {
                resultScrollArea->add(new TextBox(40, y, 300, 25, temp->vertex->data));

                y += 40;

                if (temp->parent != nullptr) {
                    resultScrollArea->add(new TextBox(40, y, 300, 25, "\t Flight Time:" + to_string(temp->weight) + " hours"));
                    y += 40;
                }
                temp = temp->parent;
            }
            

            window->redraw();

        } else {
            cout << "There is no path" << endl;
        }
    }
}

Application::Application() {
    initData();
    initInterface();
}