from MoteurJeu import Force3
from IA import IA 

game_mode = "IA vs Player"
IA_level = "Moyen"

def choose_difficulty(level): 
    if level == "Moyen" : 
        return 5
    elif level == "Difficile" : 
        return 7 
    elif level == "Impossible" : 
        return 9
    else : 
        return 3 



def human_turn(game):
    print ("A votre tour. Choisir une action : 1 - Poser un pion, 2 - Deplacer un pion, 3 - Glisser une case")
    game.display_board()
    statut = int(input("Votre choix :")) 
    match statut : 
        case 1 : 
            print("Choisir la case où placer votre pion")
            square = int(input("Entrez l'indice de la case choisie :"))
            game.place_pawn(square) 
        case 2 : 
            print("Choisir le pion à déplacer")
            start = int(input("Entrez l'indice de la case choisie :"))
            print("Choisir la case d'arrivee")
            destination = int(input("Entrez la case d'arrivee"))
            game.move_pawn(start,destination)
        case 3 : 
            print("Choisir la case à déplacer")
            start = int(input("Entrez l'indice de la case choisie :"))
            game.move_square(start)
        case _ : 
            print("Demande inconnue")


game_mode = "IA vs Player"
IA_level = "Facile"

ia = IA()
game = Force3()
p = choose_difficulty(IA_level)
if game_mode == "IA vs Player" : 
    ia = IA()
    while not game.game_over() :
        if game.current_player == "white" :
            to_do = ia.MinMax(game, p)
            game.play_move(to_do)
        else : 
            human_turn(game)
    print("Fin de la partie")
    print(game.winner)
    game.display_board()

elif game_mode == "IA vs IA" :
    ia_white = IA()
    ia_black = IA()
    while not game.game_over(): 
        if game.current_player == "white" :
            to_do = ia_white.MinMax(game, p)
            game.play_move(to_do)
        else : 
            to_do = ia_black.MinMax(game, p)
            game.play_move(to_do)
    print("Fin de la partie")
    print(game.winner)
    game.display_board()

