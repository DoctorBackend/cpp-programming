
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cassert>
#include <cstring>
#include <cctype>
#include <cstdlib>

using namespace std;

#include "tube.h"


/* Pre-supplied functions */

char **allocate_2D_array(int rows, int columns)
{
    char **m = new char *[rows];
    assert(m);

    for (int r = 0; r < rows; r++)
    {
        m[r] = new char[columns];
        assert(m[r]);
    }

    return m;
}


void deallocate_2D_array(char **m, int rows)
{
    for (int r = 0; r < rows; r++)
        delete [] m[r];

    delete [] m;
}


bool get_map_dimensions(const char *filename, int &height, int &width)
{
    char line[512];

    ifstream input(filename);

    height = width = 0;

    input.getline(line, 512);

    while (input)
    {
        if ((int)strlen(line) > width)
            width = strlen(line);

        height++;
        input.getline(line, 512);
    }

    if (height > 0)
        return true;

    return false;
}


char **load_map(const char *filename, int &height, int &width)
{
    bool success = get_map_dimensions(filename, height, width);

    if (!success)
        return NULL;

    char **m = allocate_2D_array(height, width);

    ifstream input(filename);

    char line[512];
    char space[] = " ";

    for (int r = 0; r < height; r++)
    {
        input.getline(line, 512);
        strcpy(m[r], line);

        while ((int)strlen(m[r]) < width)
            strcat(m[r], space);
    }

    return m;
}


void print_map(char **m, int height, int width)
{
    cout << setw(2) << " " << " ";

    for (int c = 0; c < width; c++)
    {
        if (c && (c % 10) == 0)
            cout << c / 10;
        else
            cout << " ";
    }

    cout << endl;

    cout << setw(2) << " " << " ";

    for (int c = 0; c < width; c++)
        cout << (c % 10);

    cout << endl;

    for (int r = 0; r < height; r++)
    {
        cout << setw(2) << r << " ";

        for (int c = 0; c < width; c++)
            cout << m[r][c];

        cout << endl;
    }
}


const char *error_description(int code)
{
    switch (code)
    {
        case ERROR_START_STATION_INVALID:
            return "Start station invalid";

        case ERROR_ROUTE_ENDPOINT_IS_NOT_STATION:
            return "Route endpoint is not a station";

        case ERROR_LINE_HOPPING_BETWEEN_STATIONS:
            return "Line hopping between stations not possible";

        case ERROR_BACKTRACKING_BETWEEN_STATIONS:
            return "Backtracking along line between stations not possible";

        case ERROR_INVALID_DIRECTION:
            return "Invalid direction";

        case ERROR_OFF_TRACK:
            return "Route goes off track";

        case ERROR_OUT_OF_BOUNDS:
            return "Route goes off map";
    }

    return "Unknown error";
}


Direction string_to_direction(const char *token)
{
    const char *strings[] = {"N", "S", "W", "E", "NE", "NW", "SE", "SW"};

    for (int n = 0; n < 8; n++)
    {
        if (!strcmp(token, strings[n]))
            return (Direction)n;
    }

    return INVALID_DIRECTION;
}


/* Your functions */




bool get_symbol_position(char **map, int height, int width,
                         char target, int &r, int &c)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (map[i][j] == target)
            {
                r = i;
                c = j;
                return true;
            }
        }
    }

    r = -1;
    c = -1;

    return false;
}


char get_char(const char *filename, const char *name)
{
    char buffer[128];
    char ch;

    ifstream in(filename);

    if (!in.is_open())
        return ' ';

    while (in.get(ch))
    {
        in.get();
        in.getline(buffer, 128);

        if (!strcmp(buffer, name))
        {
            in.close();
            return ch;
        }
    }

    in.close();

    return ' ';
}


char get_symbol_for_station_or_line(const char *name)
{
    char ch = get_char("stations.txt", name);

    if (ch != ' ')
        return ch;

    return get_char("tube.txt", name);
}



bool get_station_name(char letter, char *name)
{
    char buffer[128];
    char ch;

    ifstream in("stations.txt");

    if (!in.is_open())
        return false;

    while (in.get(ch))
    {
        in.get();
        in.getline(buffer, 128);

        if (ch == letter)
        {
            strcpy(name, buffer);
            in.close();
            return true;
        }
    }

    in.close();

    return false;
}




int validate_route(char **map, int height, int width,
                   const char *start_station,
                   const char *route,
                   char *destination)
{
    char start = get_char("stations.txt", start_station);

    if (start == ' ')
        return ERROR_START_STATION_INVALID;

    int row;
    int column;

    get_symbol_position(map, height, width, start, row, column);


    // Convert the route into individual directions.

    char route_copy[512];
    strcpy(route_copy, route);

    Direction directions[512];

    char *token = strtok(route_copy, ",");
    int count = 0;

    while (token != NULL)
    {
        Direction direction = string_to_direction(token);

        if (direction == INVALID_DIRECTION)
            return ERROR_INVALID_DIRECTION;

        directions[count] = direction;
        count++;

        token = strtok(NULL, ",");
    }


    int line_changes = 0;
    char current_line = '\0';

    Direction previous_direction = INVALID_DIRECTION;


    for (int i = 0; i < count; i++)
    {
        char previous_cell = map[row][column];

        // Move to the next cell.

        switch (directions[i])
        {
            case N:  row--; break;
            case S:  row++; break;
            case W:  column--; break;
            case E:  column++; break;
            case NE: row--; column++; break;
            case NW: row--; column--; break;
            case SE: row++; column++; break;
            case SW: row++; column--; break;

            default:
                return ERROR_INVALID_DIRECTION;
        }


        // Check map boundaries.

        if (row < 0 || row >= height ||
            column < 0 || column >= width)
        {
            return ERROR_OUT_OF_BOUNDS;
        }


        char next_cell = map[row][column];


        // Check whether the route leaves the track.

        if (next_cell == ' ')
            return ERROR_OFF_TRACK;


        // Check whether the route backtracks along a line.

        if (!isalnum(previous_cell) &&  previous_direction != INVALID_DIRECTION)
        {
            if ((previous_direction == N  && directions[i] == S) ||
                (previous_direction == S  && directions[i] == N) ||
                (previous_direction == E  && directions[i] == W) ||
                (previous_direction == W  && directions[i] == E) ||
                (previous_direction == NE && directions[i] == SW) ||
                (previous_direction == SW && directions[i] == NE) ||
                (previous_direction == NW && directions[i] == SE) ||
                (previous_direction == SE && directions[i] == NW))
            {
                return ERROR_BACKTRACKING_BETWEEN_STATIONS;
            }
        }


        // Check whether the route changes lines.

        if (!isalnum(next_cell))
        {
            if (!isalnum(previous_cell))
            {
                if (next_cell != current_line)
                    return ERROR_LINE_HOPPING_BETWEEN_STATIONS;
            }
            else
            {
                if (current_line != '\0' &&
                    current_line != next_cell)
                {
                    line_changes++;
                }

                current_line = next_cell;
            }
        }

        previous_direction = directions[i];
    }


    // Check the final destination and retrieve its name.

    if (!isalnum(map[row][column]) && !get_station_name(map[row][column], destination);)
        return ERROR_ROUTE_ENDPOINT_IS_NOT_STATION;
        
    return line_changes;
}
