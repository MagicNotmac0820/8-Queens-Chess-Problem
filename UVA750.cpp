#include <bits/stdc++.h>
using std::string ;
using std::array ;
using std::vector ;
using Board = array<array<int,8>,8> ;

template<typename ExecutionPolicy>
void update_row(
    Board &board , int curr_row ,
    const ExecutionPolicy &func
){
    for( int i = 0 ; i < 8 ; ++i )
        func(board[curr_row][i]) ;

    return ;
}

template<typename ExecutionPolicy>
void update_col(
    Board &board , int curr_col ,
    const ExecutionPolicy &func
){
    for( int i = 0 ; i < 8 ; ++i )
        func(board[i][curr_col]) ;

    return ;
}

template<typename ExecutionPolicy>
void update_diagonal(
    Board &board , int curr_row , int curr_col ,
    const ExecutionPolicy &func
){
    func(board[curr_row][curr_col]) ;
    for( int i = 1 ; std::min(curr_row,curr_col) - i >= 0 ; ++i )
        func(board[curr_row-i][curr_col-i]) ;
    for( int i = 1 ; std::max(curr_row,curr_col) + i < 8 ; ++i )
        func(board[curr_row+i][curr_col+i]) ;

    return ;
}

template<typename ExecutionPolicy>
void update_anti_diagonal(
    Board &board , int curr_row , int curr_col ,
    const ExecutionPolicy &func 
){
    func(board[curr_row][curr_col]) ;
    for(
        int i = 1 ;
        curr_row-i >= 0 && curr_col+i < 8 ;
        ++i
    )
        func(board[curr_row-i][curr_col+i]) ;
    for(
        int i = 1 ; curr_row+i < 8 && curr_col-i >= 0 ;
        ++i
    )
        func(board[curr_row+i][curr_col-i]) ;

    return ;
}

void increment( int &element ){
    ++element ;
    return ;
}

void decrement( int &element ){
    --element ;
    return ;
}

template<typename ExecutionPolicy>
void update_board(
    Board &board , int row , int col ,
    const ExecutionPolicy &func
){
    update_row( board , row , func ) ;
    update_col( board , col , func ) ;
    update_diagonal( board , row , col , func ) ;
    update_anti_diagonal( board , row , col , func ) ;
    return ;
}

void solve_helper(
    Board &board , int idx , int begin_col ,
    vector<array<int,8>> &solutions , array<int,8> &path
){
    if( idx >= 8 ){
        solutions.emplace_back(path) ;
        return ;
    }
    if( idx == begin_col )
        return solve_helper( board , idx+1 , begin_col , solutions , path ) ;

    for( int i = 0 ; i < 8 ; ++i ){
        if(board[i][idx])
            continue ;

        update_board( board , i , idx , increment ) ;
        path[idx] = i+1 ;
        solve_helper( board , idx+1 , begin_col , solutions , path ) ;
        update_board( board , i , idx , decrement ) ;
    }

    return ;
}

vector<array<int,8>> solve_8_queens(
    int begin_row , int begin_col
){
    Board board{} ;
    vector<array<int,8>> solutions ;
    array<int,8> path ;

    update_board( board , begin_row , begin_col , increment ) ;
    path[begin_col] = begin_row+1 ;
    solve_helper( board , 0 , begin_col , solutions , path ) ;
    update_board( board , begin_row , begin_col , decrement ) ;
    return solutions ;
}

int main(void){
    int testcase_num ;
    std::cin >> testcase_num ;

    for( int i = 0 ; i < testcase_num ; ++i ){
        int begin_row , begin_col ;
        std::cin >> begin_row >> begin_col ;

        if(i)
            printf("\n") ;
        printf("SOLN%7cCOLUMN\n", ' ' ) ;
        printf("%2c%6c", '#' , ' ' ) ;
        for( int j = 1 ; j <= 8 ; ++j ){
            std::cout << j ;

            if( j == 8 )
                std::cout << '\n' ;
            else
                std::cout << ' ' ;
        }
        std::cout << '\n' ;

        vector<array<int,8>> solutions = 
            solve_8_queens( begin_row-1 , begin_col-1 ) ;
        for( int i = 0 ; static_cast<size_t>(i) < solutions.size() ; ++i ){
            printf("%2d%6c", i+1 , ' ' ) ;
            for( int j = 1 ; j <= 8 ; ++j ){
                std::cout << solutions[i][j-1] ;

                if( j == 8 )
                    std::cout << '\n' ;
                else
                    std::cout << ' ' ;
            }
        }
    }

    return EXIT_SUCCESS ;
}
