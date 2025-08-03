#include <iostream>
#include <xutility>
#include "vector.h"
#include "vectorList.h"
#include "chainList.h"
#include "linkstack.h"

int main2() {
    /*vector<int> a;
    vector<int> b;
    a.push_back(2);

    b = a;
    std::cout << "hello world" << a[0] << b[0];*/

    //vectorList<int> nums1;
    //for (int i = 0; i < 31; ++i)
    //    nums1.push_back(i);
    //std::cout << nums1.get(20) << std::endl;
    //nums1[30] = 0;
    //std::cout << nums1 << std::endl;
    //nums1.pop_back();
    //for (auto it = nums1.begin(); it < nums1.end(); ++it) {
    //    std::cout << *it << " ";
    //}
    //vectorList<int> nums2;
    //nums2.push_back(1);
    ///*nums1.swap(nums2);*/
    //std::cout << nums1 << std::endl << nums2 << std::endl;

    //chainList<int> numChain1, numChain2;
    //for (int i = 1; i <= 20; ++i) {
    //    numChain1.insert(i, i);
    //    numChain2.insert(i, i);
    //}
    //numChain1.pop_front();
    //std::cout << "after numChain1.pop_front(): " << numChain1 << std::endl << "numChain1.size(): " << numChain1.size() << std::endl;
    ////numChain1.setSize(15);
    //std::cout << "numChain1: " << numChain1 << std::endl;
    ////cout << "numChain1 == numChain2: " << (numChain1 == numChain2) << endl;
    //std::cout << "numChain1.front(): " << numChain1.front() << std::endl;
    //numChain1.front() = 1;
    //std::cout << "after numChain1.front() = 1, numChain1: " << numChain1 << std::endl;
    ////numChain1.removeRange(11, 14);
    ////cout << "after numChain1.removeRange(11, 14): " << numChain1 << endl;
    ///*numChain1.set(4, 0);
    //cout << "after numChain1.set(4, 0): " << numChain1 << endl;
    //cout << "numChain1: " << numChain1 << endl;*/
    ///*cout << numChain1.lastIndexOf(0) << " " << numChain1.lastIndexOf(11) << endl;
    //cout << "numChain1 == numChain2: " << (numChain1 == numChain2) << endl;
    //cout << "numChain1 < numChain2: " << (numChain1 < numChain2) << endl;*/

    ///*numChain1.swap(numChain2);
    //cout << "numChain1: " << numChain1 << endl << "numChain2: " << numChain2 << endl;

    //numChain1.reverse();
    //cout << "numChain1.reverse(): " << numChain1 << endl;
    //*/

    linkStack<int> lsk;
    for (int i = 0; i < 20; i++) {
        lsk.push(i);
    }

    std::cout << lsk << std::endl;

    std::cout << lsk.top() << std::endl;

    lsk.pop();

    std::cout << lsk << std::endl;

    return 0;
}