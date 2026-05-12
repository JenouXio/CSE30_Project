#ifndef APPLICATION_H
#define APPLICATION_H

#include <bobcat_ui/all.h>
#include <FL/Fl_Scroll.H>
#include <Graph.h>

class Application : public bobcat::Application_ {
    bobcat::Window* window;
    bobcat::Dropdown* fromDropdown;
    bobcat::Dropdown* toDropdown;

    bobcat::Button* searchButton;

    Fl_Scroll* resultScrollArea;

    Graph g;
    ArrayList<Vertex*> cities;

    void initData();
    void initInterface();

    void onClick(bobcat::Widget* sender);
    
public:
    Application();
};

#endif

