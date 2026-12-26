//
//
#ifndef IGL_SORTABLE_ROW_H
#define IGL_SORTABLE_ROW_H

// Simple class to contain a rowvector which allows rowwise sorting and
// reordering
#include <Eigen/Core>

namespace igl
{
// Templates:
//   T  should be a matrix that implements .size(), and operator(int i)
template <typename T>
class SortableRow
{
public:
    T data;
public:
    SortableRow():data(){};
    SortableRow(const T & data):data(data){};
    bool operator<(const SortableRow & that) const
    {
        // Lexicographical
        int minc = (this->data.size() < that.data.size()?
                        this->data.size() : that.data.size());
        // loop over columns
        for(int i = 0;i<minc;i++)
        {
            if(this->data(i) == that.data(i))
            {
                continue;
            }
            return this->data(i) < that.data(i);
        }
        // All characters the same, comes done to length
        return this->data.size()<that.data.size();
    };
    bool operator==(const SortableRow & that) const
    {
        if(this->data.size() != that.data.size())
        {
            return false;
        }
        for(int i = 0;i<this->data.size();i++)
        {
            if(this->data(i) != that.data(i))
            {
                return false;
            }
        }
        return true;
    };
    bool operator!=(const SortableRow & that) const
    {
        return !(*this == that);
    };
};
}

#endif
