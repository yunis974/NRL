#pragma once
#include "type.h"
#include <cstdint>
#include <memory>
#include <vector>

// Base class of everything that can be drawn.
// A node owns its children (std::unique_ptr), they are destroyed with it.
class Node
{
public:
    Node(){}
    virtual ~Node() {}

    Transform transform;
    Style style;
    Node *parent = nullptr;
    uint16_t id = 0;

    // takes ownership of the child, returns a raw pointer to it (still owned by this node)
    Node* AddChild(std::unique_ptr<Node> child);
    // removes and destroys the child, does nothing if it's not a child of this node
    void RemoveChild(Node* child);
    const std::vector<std::unique_ptr<Node>>& GetChildren() const;

    // position on the screen, computed by going up the whole parent chain
    Position GetGlobalPosition() const;
    // opacity multiplied by the opacity of all the parents
    float GetGlobalOpacity() const;

    // draws this node then its children (nothing if the node is invisible)
    void Render();
    // draws only this node, overridden by each node type
    virtual void Draw() {};

protected:
    // alpha to use when drawing: color alpha * global opacity (0 to 255)
    uint8_t GetDrawAlpha() const;

    std::vector<std::unique_ptr<Node>> children;
};

