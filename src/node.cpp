#include "node.hpp"

Node* Node::AddChild(std::unique_ptr<Node> child)
{
    if(child == nullptr)
    {
        return nullptr;
    }

    child->parent = this;
    children.push_back(std::move(child));
    return children.back().get();
}

void Node::RemoveChild(Node* child)
{
    for(size_t i = 0; i < children.size(); i++)
    {
        if(children[i].get() == child)
        {
            children.erase(children.begin() + i);
            return;
        }
    }
}

const std::vector<std::unique_ptr<Node>>& Node::GetChildren() const
{
    return children;
}

Position Node::GetGlobalPosition() const
{
    Position result = transform.position;

    // walk up the whole chain, not only the direct parent
    const Node* current = parent;
    while(current != nullptr)
    {
        result.x += current->transform.position.x;
        result.y += current->transform.position.y;
        current = current->parent;
    }

    return result;
}

float Node::GetGlobalOpacity() const
{
    float result = style.opacity;

    const Node* current = parent;
    while(current != nullptr)
    {
        result *= current->style.opacity;
        current = current->parent;
    }

    return result;
}

uint8_t Node::GetDrawAlpha() const
{
    float alpha = style.color.a * GetGlobalOpacity();

    if(alpha < 0.f) alpha = 0.f;
    if(alpha > 255.f) alpha = 255.f;

    return (uint8_t)alpha;
}

void Node::Render()
{
    if(!style.visible)
    {
        return;
    }

    Draw();

    // parent first, then children in the order they were added
    for(auto& child : children)
    {
        child->Render();
    }
}
