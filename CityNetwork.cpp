#include "CityNetwork.h"

#include <iostream>
#include <fstream>

// Converts text like "25" into the number 25.
// If the text has anything except digits, it returns 0.
int toNumber(string text)
{
    if (text.empty())
    {
        return 0;
    }

    int result = 0;

    int length = text.length();

    for (int i = 0; i < length; i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return 0;
        }
        result = result * 10 + (text[i] - '0');
    }

    return result;
}

CityGraph::CityGraph()
{
    capacity = 5;
    vertexCount = 0;
    names = new string[capacity];
    heads = new Edge*[capacity];
    matrix = new int*[capacity];

    for (int i = 0; i < capacity; i++)
    {
        heads[i] = 0;
        matrix[i] = new int[capacity];

        for (int j = 0; j < capacity; j++)
        {
            matrix[i][j] = 0;
        }
    }
}

// Frees all memory used by the graph.
CityGraph::~CityGraph()
{
    for (int i = 0; i < vertexCount; i++)
    {
        Edge* current = heads[i];

        while (current != 0)
        {
            Edge* temp = current;
            current = current->next;
            delete temp;
        }
    }

    for (int i = 0; i < capacity; i++)
    {
        delete[] matrix[i];
    }

    delete[] matrix;
    delete[] names;
    delete[] heads;
}

// Makes the graph twice as big when it is full.
void CityGraph::grow()
{
    int newCapacity = capacity * 2;
    string* newNames = new string[newCapacity];
    Edge** newHeads = new Edge*[newCapacity];
    int** newMatrix = new int*[newCapacity];

    for (int i = 0; i < newCapacity; i++)
    {
        newHeads[i] = 0;
        newMatrix[i] = new int[newCapacity];

        for (int j = 0; j < newCapacity; j++)
        {
            newMatrix[i][j] = 0;
        }
    }

    for (int i = 0; i < vertexCount; i++)
    {
        newNames[i] = names[i];
        newHeads[i] = heads[i];

        for (int j = 0; j < vertexCount; j++)
        {
            newMatrix[i][j] = matrix[i][j];
        }
    }

    for (int i = 0; i < capacity; i++)
    {
        delete[] matrix[i];
    }
    delete[] matrix;
    delete[] names;
    delete[] heads;

    names = newNames;
    heads = newHeads;
    matrix = newMatrix;
    capacity = newCapacity;
}

bool CityGraph::addLocation(string name)
{
    if (getIndex(name) != -1)
    {
        return false;
    }

    if (vertexCount == capacity)
    {
        grow();
    }

    names[vertexCount] = name;
    heads[vertexCount] = 0;

    for (int i = 0; i < capacity; i++)
    {
        matrix[vertexCount][i] = 0;
        matrix[i][vertexCount] = 0;
    }

    vertexCount++;
    return true;
}

bool CityGraph::addRoad(string from, string to, int weight)
{
    int a = getIndex(from);
    int b = getIndex(to);

    if (a == -1 || b == -1 || weight <= 0 || a == b)
    {
        return false;
    }

    if (matrix[a][b] != 0)
    {
        return false;
    }

    Edge* first = new Edge;
    first->destination = b;
    first->weight = weight;
    first->next = heads[a];
    heads[a] = first;

    Edge* second = new Edge;
    second->destination = a;
    second->weight = weight;
    second->next = heads[b];
    heads[b] = second;

    matrix[a][b] = weight;
    matrix[b][a] = weight;

    return true;
}

int CityGraph::getIndex(string name)
{
    for (int i = 0; i < vertexCount; i++)
    {
        if (names[i] == name)
        {
            return i;
        }
    }
    return -1;
}

string CityGraph::getName(int index)
{
    if (index < 0 || index >= vertexCount)
    {
        return "";
    }
    return names[index];
}

int CityGraph::getVertexCount()
{
    return vertexCount;
}

Edge* CityGraph::getEdges(int index)
{
    if (index < 0 || index >= vertexCount)
    {
        return 0;
    }
    return heads[index];
}

int CityGraph::getWeight(int from, int to)
{
    if (from < 0 || from >= vertexCount || to < 0 || to >= vertexCount)
    {
        return 0;
    }
    return matrix[from][to];
}

void CityGraph::display()
{
    cout << "\nAdjacency List:\n";

    for (int i = 0; i < vertexCount; i++)
    {
        cout << names[i] << ": ";
        Edge* current = heads[i];

        while (current != 0)
        {
            cout << names[current->destination] << "(" << current->weight << ") -> ";
            current = current->next;
        }

        cout << "NULL\n";
    }

    cout << "\nAdjacency Matrix:\n    ";

    for (int i = 0; i < vertexCount; i++)
    {
        cout << i << " ";
    }
    cout << "\n";

    for (int i = 0; i < vertexCount; i++)
    {
        cout << i << " | ";

        for (int j = 0; j < vertexCount; j++)
        {
            cout << matrix[i][j] << " ";
        }
        cout << "\n";
    }
}

// Reads the file. Line formats:
//   L|Location Name
//   R|First Location|Second Location|Distance
bool CityGraph::loadFromFile(string fileName)
{
    ifstream file(fileName.c_str());

    if (!file)
    {
        return false;
    }

    string line;
    bool firstLine = true;

    while (getline(file, line))
    {
        // Notepad can add 3 hidden characters (BOM) at the start of the file.
        // Remove them so the first line is read correctly.
        if (firstLine)
        {
            if (line.size() >= 3 &&line[0] == (char)0xEF &&line[1] == (char)0xBB &&line[2] == (char)0xBF)
            {
                line = line.substr(3);
            }
            firstLine = false;
        }

        // Windows files end each line with a hidden '\r'. Remove it.
        if (!line.empty() && line[line.length() - 1] == '\r')
        {
            line = line.substr(0, line.length() - 1);
        }

        if (line.size() > 2 && line[0] == 'L' && line[1] == '|')
        {
            // Location line
            addLocation(line.substr(2));
        }
        else if (line.size() > 2 && line[0] == 'R' && line[1] == '|')
        {
            // Road line: split into from, to, distance using the '|' signs
            string rest = line.substr(2);
            int p1 = rest.find('|');

            if (p1 == -1)
            {
                continue;
            }

            int p2 = rest.find('|', p1 + 1);

            if (p2 == -1)
            {
                continue;
            }

            string from = rest.substr(0, p1);
            string to = rest.substr(p1 + 1, p2 - p1 - 1);
            string weightText = rest.substr(p2 + 1);
            
            addRoad(from, to, toNumber(weightText));
        }
    }

    file.close();
    return true;
}