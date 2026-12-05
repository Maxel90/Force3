# -*- coding: utf-8 -*-
"""
Created on Mon Nov 23 23:59:00 2026
@author: aysse
"""


class Case:
    def __init__(self):
        self.square = True
        self.pawn = None


class Force3:
    def __init__(self):
        self.board = []
        self.current_player = "white"
        self.number_white_pawn = 0
        self.number_black_pawn = 0
        self.winner = None
        self.game_ended = False
        self.initialize_board()
        self.forbidden_double_move = None
        self.forbidden_simple_move = None
        self.double_moves = {
            0: {1: 2, 3: 6},
            1: {4: 7},
            2: {1: 0, 5: 8},
            3: {4: 5},
            5: {4: 3},
            6: {3: 0, 7: 8},
            7: {4: 1},
            8: {5: 2, 7: 6},
        }

    def initialize_board(self):
        for i in range(9):
            new_case = Case()
            self.board.append(new_case)
        self.board[4].square = False

    def copy(self):
        new_game = Force3()
        new_game.current_player = self.current_player
        new_game.number_white_pawn = self.number_white_pawn
        new_game.number_black_pawn = self.number_black_pawn
        new_game.winner = self.winner
        new_game.game_ended = self.game_ended
        new_game.forbidden_double_move = self.forbidden_double_move
        new_game.forbidden_simple_move = self.forbidden_simple_move
        for i in range(9):
            new_game.board[i].square = self.board[i].square
            new_game.board[i].pawn = self.board[i].pawn
        return new_game

    # pour faire les tests lors du codage
    def display_board(self):
        for i in range(9):
            # empty case
            if self.board[i].square == False:
                print("E", end=" ")
            # white pawn
            elif self.board[i].pawn == "white":
                print("SW", end=" ")
            # black pawn
            elif self.board[i].pawn == "black":
                print("SB", end=" ")
            # square without pawn
            else:
                print("S", end=" ")
            # line break
            if (i + 1) % 3 == 0:
                print()

    def find_empty_square(self):
        for i in range(9):
            if self.board[i].square == False:
                return i

    def can_place_pawn(self, square):
        if square < 0 or square > 8:
            return False
        # Not enough pawn
        if self.current_player == "white" and self.number_white_pawn >= 3:
            return False
        if self.current_player == "black" and self.number_black_pawn >= 3:
            return False
        # if empty case
        if self.board[square].square == False:
            return False
        # if pawn already present
        if self.board[square].pawn is not None:
            return False
        return True

    def place_pawn(self, square):
        if self.can_place_pawn(square):
            if self.current_player == "white":
                self.board[square].pawn = "white"
                self.number_white_pawn += 1
            else:
                self.board[square].pawn = "black"
                self.number_black_pawn += 1
            # remise a 0 des mouv interdit
            self.forbidden_double_move = None
            self.forbidden_simple_move = None
            self.check_win()
            if not self.game_ended:
                self.switch_player()
            return True
        else:
            return False

    def can_move_pawn(self, start, destination):
        if start < 0 or start > 8:
            return False
        if destination < 0 or destination > 8:
            return False
        if self.board[start].pawn is None:
            return False
        if self.current_player == "white":
            if self.board[start].pawn != "white":
                return False
        if self.current_player == "black":
            if self.board[start].pawn != "black":
                return False
        if not self.board[destination].square:
            return False
        if self.board[destination].pawn is not None:
            return False
        return True

    # logique temp
    def move_pawn(self, start, destination):
        if self.can_move_pawn(start, destination):
            pawn = self.board[start].pawn
            self.board[start].pawn = None
            self.board[destination].pawn = pawn
            # remise a 0 des mouv interdit
            self.forbidden_double_move = None
            self.forbidden_simple_move = None
            self.check_win()
            if not self.game_ended:
                self.switch_player()
            return True
        else:
            return False

    def can_move_square(self, start, check_simple_forbidden=True):
        if start < 0 or start > 8:
            return False
        # List of all neighbors for each square
        neighbors = {
            0: [1, 3],
            1: [0, 2, 4],
            2: [1, 5],
            3: [0, 4, 6],
            4: [1, 3, 5, 7],
            5: [2, 4, 8],
            6: [3, 7],
            7: [4, 6, 8],
            8: [5, 7],
        }
        if self.board[start].square == False:
            return False
        empty = self.find_empty_square()
        if check_simple_forbidden and self.forbidden_simple_move == (empty, start):
            return False
        if empty in neighbors[start]:
            return True
        return False

    def move_square_noswitch(self, start, check_simple_forbidden=True):
        if self.can_move_square(start, check_simple_forbidden):
            empty = self.find_empty_square()
            square_pawn = self.board[start].pawn
            self.board[empty].square = True
            self.board[empty].pawn = square_pawn
            self.board[start].square = False
            self.board[start].pawn = None
            self.check_win()
            return True
        return False

    def move_square(self, start):
        # stock de la case vide pour le mouv inverse simple
        old_empty = self.find_empty_square()
        if self.move_square_noswitch(start) == False:
            return False
        # stock du mouv inverse simple
        self.forbidden_simple_move = (start, old_empty)
        # remise a 0 du mouv interdit
        self.forbidden_double_move = None
        if not self.game_ended:
            self.switch_player()
        return True

    def can_double_move(self):
        empty = self.find_empty_square()
        if empty != 4:
            return True
        return False

    def double_move_square(self, first):
        if self.can_double_move() == False:
            return False
        empty = self.find_empty_square()
        if empty not in self.double_moves:
            return False
        if first not in self.double_moves[empty]:
            return False
        if self.forbidden_double_move == (empty, first):
            return False
        second = self.double_moves[empty][first]
        if self.can_move_square(first, check_simple_forbidden=False) == False:
            return False
        self.move_square_noswitch(first, check_simple_forbidden=False)
        if self.can_move_square(second, check_simple_forbidden=False) == False:
            return False
        self.move_square_noswitch(second, check_simple_forbidden=False)
        self.check_win()
        if not self.game_ended:
            self.switch_player()
        # nouvelle case vide pour gerer le mouv interdit
        new_empty = self.find_empty_square()
        self.forbidden_double_move = (new_empty, first)
        self.forbidden_simple_move = None
        return True

    def check_alignment(self, a, b, c):
        pawn1 = self.board[a].pawn
        pawn2 = self.board[b].pawn
        pawn3 = self.board[c].pawn
        if pawn1 == "white" and pawn2 == "white" and pawn3 == "white":
            return "white"
        if pawn1 == "black" and pawn2 == "black" and pawn3 == "black":
            return "black"
        return None

    def check_win(self):
        # List of all winning positions
        alignments = [
            (0, 1, 2), (3, 4, 5), (6, 7, 8),
            (0, 3, 6), (1, 4, 7), (2, 5, 8),
            (0, 4, 8), (2, 4, 6),
        ]
        for a, b, c in alignments:
            result = self.check_alignment(a, b, c)
            if result is not None:
                self.winner = result
                self.game_ended = True
                return True
        return False

    def switch_player(self):
        if self.current_player == "white":
            self.current_player = "black"
        else:
            self.current_player = "white"

    # List of possible moves for IA
    def possible_moves(self):
        moves = []
        for i in range(9):
            # possibilite des placement de pion
            if self.can_place_pawn(i):
                moves.append(("place_pawn", i))
            # possibilite des deplacement de carre
            if self.can_move_square(i):
                moves.append(("move_square", i))
        # possibilite des doubles deplacements
        if self.can_double_move():
            empty = self.find_empty_square()
            if empty in self.double_moves:
                for first in self.double_moves[empty]:
                    if self.forbidden_double_move != (empty, first):
                        moves.append(("double_move", first))
        # possibilite de deplacement de pion
        for start in range(9):
            for destination in range(9):
                if self.can_move_pawn(start, destination):
                    moves.append(("move_pawn", start, destination))
        return moves

    def play_move(self, move):
        move_type = move[0]
        if move_type == "place_pawn":
            return self.place_pawn(move[1])
        elif move_type == "move_square":
            return self.move_square(move[1])
        elif move_type == "move_pawn":
            return self.move_pawn(move[1], move[2])
        elif move_type == "double_move":
            return self.double_move_square(move[1])
        return False

    def game_over(self):
        return self.game_ended

    def get_winner(self):
        return self.winner

    def get_board(self):
        return self.board


if __name__ == "__main__":
    game = Force3()
    while not game.game_ended:
        game.display_board()
        print()
        print("Joueur :", game.current_player)
        choice = input(
            "1=poser, 2=deplacer pion, 3=deplacer carre, 4=Quitter : "
        )
        if choice == "1":
            square = int(input("Case : "))
            print(game.place_pawn(square))
        elif choice == "2":
            start = int(input("Depart : "))
            destination = int(input("Arrivee : "))
            print(game.move_pawn(start, destination))
        elif choice == "3":
            mode = input("s = simple, d = double : ")
            if mode == "s":
                start = int(input("Case a deplacer : "))
                print(game.move_square(start))
            elif mode == "d":
                first = int(input("Premier carre : "))
                print(game.double_move_square(first))
        elif choice == "4":
            break
    print()
    print("Gagnant :", game.winner)