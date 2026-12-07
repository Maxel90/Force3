
from projet import Force3
import random 

class algo_ia:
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
    
    def evaluate(self,state, depth):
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
            return 10000 + depth 
        elif winner == "black" : 
            return -10000 - depth 
        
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
        if state.number_black_pawn == 2 : 
            score -= 5 
            
        # no pawn to place 
        if state.number_white_pawn == 3 : 
            score += 10 ; 
        if state.number_black_pawn == 3 : 
            score -= 10 ; 
            
        ## moving empty square tests 
        # no restriction 
        if state.board[4].square and state.forbidden_double_move == None and state.current_player == "white": 
            score += 10
        elif state.board[4].square and state.forbidden_double_move == None and state.current_player == "black": 
            score -= 10 
        # restriction 
        elif state.board[4].square and state.forbidden_double_move is not None and state.current_player == "white": 
            score += 5
        elif state.board[4].square and state.forbidden_double_move is not None and state.current_player == "black": 
            score -= 5
            
        return score ; 
      
    def random_first_move(self,state) : 
        """ Chooses randomly where the current IA player should place its first pawn
        
            Args : 
                state : current game state 
            Returns : 
                A random move for the current player to do  
        """
        moves = []
        for m in state.possible_moves() : 
            if m[0] == "place_pawn" : 
                moves.append(m)
        return random.choice(moves)
            
        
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
            return float(self.evaluate(state, depth)), None 
        else : 
            states = self.successors(state) 
            if not states : 
                return float(self.evaluate(state,depth)), None 
            best_score = float("-inf")
            best_action = states[0][0]
            for a,s in states : 
                score,_ = self.MinValue(s,depth-1, alpha, beta)
                if score > best_score :
                    best_score = score 
                    best_action = a 
                # Beta Cutoff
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
            return float(self.evaluate(state,depth)), None 
        else : 
            states = self.successors(state) 
            if not states : 
                return float(self.evaluate(state,depth)), None 
            best_score = float("inf")
            best_action = states[0][0]
            for a,s in states : 
                score,_ = self.MaxValue(s,depth-1, alpha, beta)
                if score < best_score :
                    best_score = score 
                    best_action = a 
                # Alpha Cutoff 
                if best_score <= alpha :
                    return best_score, best_action 
                beta = min(beta, best_score)
        return best_score, best_action 
            
    def MinMax(self,state,depth):
        """Determines the best move to play for the current player.

       Args:
           state : Current game state.
           depth : Maximum search depth.

       Returns:
           The best action for the current player. If it is the first move for the current player, the move is randomly chosen. 
       """
       
        is_first_move = (not state.board[4].square and((state.current_player == "white" and state.number_white_pawn == 0) or (state.current_player == "black" and state.number_black_pawn == 0)))
        if is_first_move:
            return self.random_first_move(state)
        if state.current_player == "white" :
            _, best_action = self.MaxValue(state,depth, float("-inf"), float("inf"))
        else :
            _, best_action = self.MinValue(state,depth, float("-inf"), float("inf"))
        return best_action 
    
    
