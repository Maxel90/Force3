
from projet import Force3

class IA :
    """ Artificial Intelligent agent using the MinMax algorithm with Alpha-Beta pruning """    
    
    def successors (self,state):
        """ Generate all possible successor states for a given game state
        Args : 
            state : the current game state
        Returns : 
            successors : List of pairs containing (action, new_state)
        """
        moves = state.possible_moves()
        successors = []
        for mouvement in moves :
            new_state = state.copy()
            new_state.play_move(mouvement)
            successors.append((mouvement, new_state))
        
        return successors  
    
    def evaluate(self,state):
        """Evaluates the heuristic score of a board state for the MAX player (white pawns).
        Args:
            state : The game state to evaluate.
        Returns:
            score : The score MAX player will gain if this is the final state of the game 
        """
        
        score = 0 
        # victory  
        winner = state.get_winner()
        if winner == "white": 
            return 10000
        elif winner == "black" : 
            return -10000  
        
        # Potential alignments evaluation
        winning_axes = [(0,1,2), (3,4,5), (6,7,8), 
                        (0,3,6), (1,4,7), (2,5,8), 
                        (0,4,8), (2,4,6)]
        
        for a,b,c in winning_axes : 
            c1, c2, c3 = state.board[a], state.board[b], state.board[c]
            pawns = [c1.pawn if c1.square else "EMPTY", 
                     c2.pawn if c2.square else "EMPTY",
                     c3.pawn if c3.square else "EMPTY"]
            
            w_count = pawns.count("white")
            b_count = pawns.count("black")
            empty_count = pawns.count("EMPTY")
            none_count = pawns.count(None)
            
            #two pawn alignement with square case 
            if w_count == 2 and none_count == 1 : 
                score += 2000 
            elif b_count == 2 and none_count == 1: 
                score -= 2000 
            #two pawn alignement with empty case 
            elif w_count ==2 and empty_count ==1 : 
                score += 1000 
            elif b_count ==2 and empty_count == 1 : 
                score -= 1000 
            # only pawn in axis  
            elif w_count ==1 and b_count == 0 : 
                score += 10 
            elif b_count ==1 and w_count == 0 :
                score -= 10

        
        ## strategic positions evaluation 
        # central square 
        if state.board[4].square :
            if state.board[4].pawn == "white": 
                score += 25 
            elif state.board[4].pawn == "black" :
                score -= 25 
            
        # corners 
        corners = [0,2,6,8]
        for c in corners : 
            if state.board[c].square :
                if state.board[c].pawn =="white" :
                    score += 15 
                elif state.board[c].pawn =="black" :
                    score -= 15 
                
        ## remaining pawns count evaluation 
        # only one pawn to place 
        if state.number_white_pawn == 2:
            score += 5 
        elif state.number_black_pawn == 2 : 
            score -= 5 
            
        # no pawn to place 
        if state.number_white_pawn == 3 : 
            score += 10 ; 
        elif state.number_black_pawn == 3 : 
            score -= 10 ; 
            
        ## moving empty square tests 
        # no restriction 
        
        # restriction 
        
        return score ; 
        
        
    def MaxValue(self,state,depth, alpha, beta):
        """Computes the move maximizing the score for the MAX player.

       Args:
           state : Current game state.
           depth: Remaining depth to explore.
           alpha : Best score guaranteed for MAX.
           beta : Best score guaranteed for MIN.

       Returns:
           Best score possible for MAX with the action to execute to achieve this score.
       """
        
        best_action = None 
        if state.game_over() or depth==0 :
            return float(self.evaluate(state)), None 
        else : 
            best_score = float("-inf") 
            states = self.successors(state) 
            for a,s in states : 
                score,_ = self.MinValue(s,depth-1, alpha, beta)
                if score > best_score :
                    best_score = score 
                    best_action = a 
                # Alpha Cutoff
                if best_score >= beta :
                    return best_score, best_action
                alpha = max(alpha,best_score)
        return best_score, best_action 
    
    def MinValue(self,state,depth, alpha, beta): 
        """Computes the move minimizing the score for the MAX player.

       Args:
           state : Current game state.
           depth : Remaining depth to explore.
           alpha : Best score guaranteed for MAX.
           beta : Best score guaranteed for MIN.

       Returns:
           Best score possible for MIN with the action to execute to achieve this score.
       """
       
        best_action = None 
        if state.game_over() or depth==0 :
            return float(self.evaluate(state)), None 
        else : 
            best_score = float("inf")
            states = self.successors(state) 
            for a,s in states : 
                score,_ = self.MaxValue(s,depth-1, alpha, beta)
                if score < best_score :
                    best_score = score 
                    best_action = a 
                # Beta Cutoff 
                if alpha >= best_score :
                    return best_score, best_action 
                beta = min(beta, best_score)
        return best_score, best_action 
            
    def MinMax(self,state,depth):
        """Determines the best move to play for the current player.

       Args:
           state : Current game state.
           depth : Maximum search depth.

       Returns:
           The best action for the current player
       """
        _, best_action = self.MaxValue(state,depth, float("-inf"), float("inf"))
        return best_action 
    
    
    
