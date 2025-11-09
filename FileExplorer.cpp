void draw(const std::string &msg=""){
    clear();
    int rows,cols; getmaxyx(stdscr,rows,cols);
    // Change header color to green
    attron(A_BOLD|COLOR_PAIR(4));
    mvprintw(0,0,"+------------------------------------------------------------------------------+");
    mvprintw(1,0,"| FILE EXPLORER | Path: %-60s |",currentPath.string().substr(0,60).c_str());
    mvprintw(2,0,"+------------------------------------------------------------------------------+");
    attroff(A_BOLD|COLOR_PAIR(4));

    int start=4;
    for(int i=0;i<(int)items.size() && i<rows-10;i++){
        if(i==cursor) attron(A_REVERSE|COLOR_PAIR(3));
        // Use different colors for directories and files
        if(items[i].isDir) attron(A_BOLD | COLOR_PAIR(5)); // Directory: bold blue
        else attron(COLOR_PAIR(1));                       // File: white

        mvprintw(start+i,2,"%-45s %10s %12lu bytes",
                 (items[i].isDir?(items[i].name+"/").c_str():items[i].name.c_str()),
                 items[i].perms.c_str(),items[i].size);

        if(items[i].isDir) attroff(A_BOLD | COLOR_PAIR(5));
        else attroff(COLOR_PAIR(1));
        if(i==cursor) attroff(A_REVERSE|COLOR_PAIR(3));
    }

    // Status message: magenta (unchanged)
    attron(COLOR_PAIR(6));
    mvprintw(rows-9,0,"Status: %-74s",msg.c_str());
    attroff(COLOR_PAIR(6));

    // Instructions: yellow
    attron(A_BOLD|COLOR_PAIR(2));
    mvprintw(rows-7,0,"+------------------------------------------------------------------------------+");
    mvprintw(rows-6,0,"| Move: UP/DOWN | Open: ENTER | Back: LEFT | Search: /                        |");
    mvprintw(rows-5,0,"| New File: n | Mkdir: m | Rename: r | Delete: d | Permissions: p             |");
    mvprintw(rows-4,0,"| Copy: c | Cut: x | Paste: v | Quit: q                                       |");
    mvprintw(rows-3,0,"+------------------------------------------------------------------------------+");
    attroff(A_BOLD|COLOR_PAIR(2));
    refresh();
}

