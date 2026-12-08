void main() 
{ 
	CStack *ptStack; 
	CFile fifo;				// file First In First  Out 
	CPile lifo;				// pile Last In First Out 
  
	ptStack = &fifo;				// ptStack pointe vers la pile FIFO 
	*ptStack < 0 < 1;				// empile 0 puis 1 
	cout << "pile = " << *ptStack;	// a l'ecran : pile = 0 1 
	int i; 
	*ptStack > i;						// depile dans i 
	cout << "pile = " << *ptStack << " i = " << i << endl;	// a l'ecran : pile = 1 i = 0 
 
	ptStack = &lifo;				// ptStack pointe vers la pile LIFO 
	*ptStack < 0 < 1;				// empile 0 puis 1 
	cout << "pile = " << *ptStack; // a l'ecran : pile = 0 1 
	*ptStack > i;						// depile dans i 
	cout << "pile = " << *ptStack << " i = " << i << endl;	// a l'ecran : pile = 0 i = 1 
}
