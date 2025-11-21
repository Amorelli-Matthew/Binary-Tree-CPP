program: driver.o
	g++ driver.cpp -o program -g

driver.o: driver.cpp LinkedBSearchTree.h LinkedBTree.h LinkedBTreeNode.h TreeInterface.h
	g++ -c driver.cpp -g

clean:
	rm *.o program
