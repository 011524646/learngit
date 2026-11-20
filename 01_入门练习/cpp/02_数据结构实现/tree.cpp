#include<iostream>
#include<vector>
#include<stack>
#include<queue>
struct treenode
{
	int val;
	treenode* right;
	treenode* left;
	treenode(int a) { val = a; right = nullptr; left = nullptr; }
};
class tree
{
public:
	treenode* treeroot;
	tree() { treeroot = nullptr; }
	void insert(int a,treenode*&root)
	{
		if(root)
		{
			if (a <= root->val) { insert(a, root->left); }
			else { insert(a, root->right); }
		}
		else
		{
			treenode* newtreenode = new treenode(a);
			root = newtreenode;
		}
	}
	void destory(treenode*root)
	{
		if (root == nullptr) return;
		else
		{
			destory(root->left);
			destory(root->right);
			delete root;
		}
	}
	std::vector<int> traversal_deep(treenode* root)
	{
		std::stack<treenode*> stack;
		std::vector<int> result;

		if (root == nullptr) return result;

		stack.push(root);
		while (!stack.empty())
		{
			treenode* node = stack.top();
			stack.pop();
			result.push_back(node->val);
			if (node->right != nullptr) 
			{
				stack.push(node->right);
			}
			if (node->left != nullptr)
			{
				stack.push(node->left);
			}
		}
		return result;
	}
	void tarversal1(treenode*node,std::vector<int> &vec)
	{
		treenode* current = node;
		if (!current) return ;
		else
		{
			tarversal1(current->left,vec);
			tarversal1(current->right,vec);
			vec.push_back(current->val);
		}
	}
	std::vector<int> traversal_preorder(treenode*node)
	{
		std::vector<int> vec = {};
		tarversal1(node, vec);
		return vec;
	}
	std::vector<int> traversal_level(treenode*root)
	{
		std::queue<treenode*> queue = {};
		std::vector<int> result;
		if (root != nullptr) 
		{
			queue.push(root);
			while(!queue.empty())
			{
				treenode* node = queue.front();
				queue.pop();
				result.push_back(node->val);
				if (node->left != nullptr)
				{
					queue.push(node->left);
				}
				if (node->right != nullptr)
				{
					queue.push(node->right);
				}
			}
			return result;
		}
	}
	void reverse(treenode*root)
	{
		if (!root) return;
		else
		{
			treenode* temp;
			temp=root->left;
			root->left = root->right;
			root->right = temp;
			reverse(root->left);
			reverse(root->right);
		}
	}
	int depth_max(treenode*node)
	{
		if (node)
		{
			int i = 1;
			int temp;
			temp = depth_max(node->left);
			if (depth_max(node->left) <= depth_max(node->right))
			{
				temp = depth_max(node->right);
			}
			i += temp;
			return i;
		}
		else return 0; 		
	}
	int depth_min(treenode* node)
	{
		if (node->left&&node->right)
		{
			int i = 1;
			int temp;
			temp = depth_min(node->left);
			if (depth_min(node->left) >= depth_min(node->right))
			{
				temp = depth_min(node->right);
			}
			i += temp;
			return i;
		}
		else if(node->left&&!node->right)
		{
			return 1+depth_min(node->left);
		}
		else if (!node->left && node->right)
		{
			return 1 + depth_min(node->right);
		}
		else return 0;
	}
	void route(treenode* node,std::vector<std::vector<int>> &vec, std::vector<int> path)
	{
		path.push_back(node->val);
		if (!node->left&&!node->right)
		{
			vec.push_back(path);
		}
		else if(node->left)
		{
			route(node->left,vec,path);
			path.pop_back();
		}
		else if(node->right)
		{
			route(node->right, vec,path);
			path.pop_back();
		}
	}
	void plus(treenode* other,treenode *&node)
	{
		if (!node&&!other) return;
		if (!other) return;
		else 
		{
			if (other&& node)
			{
				node->val = other->val + node->val;
			}
			else if (!other&& node) {}
			else if (other&& !node)
			{
				node = new treenode(other->val);
			}
			plus(other->left, node->left);
			plus(other->right, node->right);
		}
	}
	treenode* search(treenode*node,int target)
	{
		if (target == node->val) return node;
		else if (target > node->val)search(node->left, target);
		else search(node->right, target);
	}
};
int main()
{
	tree tree;
	tree.insert(50, tree.treeroot);
	tree.insert(520, tree.treeroot);
	tree.insert(150, tree.treeroot);
	tree.insert(40, tree.treeroot);
	tree.insert(30, tree.treeroot);
	tree.insert(46, tree.treeroot);
	std::vector<int> vec = tree.traversal_level(tree.treeroot);
	for(int i=0;i<vec.size();i++)
	{
		std::cout << vec[i] << " ";
	}
	std::cout << tree.depth_min(tree.treeroot) << std::endl;
	std::cin.get();
}