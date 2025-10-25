#include "Game.h"

Game::Game(sf::RenderWindow &window, std::string fontPath, GameMode gameMode, Player aiPlayer) : m_window(window), m_gameState(GameState::Playing), m_gameMode(gameMode), m_turnCount(0)
{
    if (gameMode == GameMode::PlayerVsAI)
    {
        GamePiece::PieceType aiPiece = aiPlayer == Player::Circle ? GamePiece::PieceType::Circle : GamePiece::PieceType::Cross;
        m_aiPlayer = std::make_unique<AIPlayer>(aiPiece);
        m_humanPlayer = aiPlayer == Player::Circle ? Player::Cross : Player::Circle;
        m_currentPlayer = aiPlayer; // AI starts first
    }
    else
    {
        m_aiPlayer = nullptr;
        m_humanPlayer = Player::Circle;
        m_currentPlayer = Player::Circle;
    }

    // Initialize the board rectangles
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            m_board[i][j] = sf::RectangleShape();
        }
    }

    if (!fontPath.empty()) // Load the font if a path is provided
    {
        if (!m_font.openFromFile(fontPath))
        {
            throw std::runtime_error("Failed to load font from " + fontPath);
        }
    }

    m_boardState.resize(3, std::vector<GamePiece::PieceType>(3, GamePiece::PieceType::None)); // Initialize board 3x3 state to None (empty)
}

Game::~Game()
{
}

void Game::ProcessEvent()
{
    while (std::optional<sf::Event> event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
        }

        // If the game is over, don't process any more moves
        if (m_gameState != GameState::Playing)
        {
            return;
        }

        // Only handle clicks if it's the human's turn and the game is playing
        if (m_gameMode == GameMode::PlayerVsAI && m_currentPlayer != m_humanPlayer)
        {
            continue; // Not the human's turn, so ignore clicks
        }

        if (event->is<sf::Event::MouseButtonPressed>())
        {
            HandleMouseClick(*event);
        }

        
    }
}

void Game::HandleMouseClick(const sf::Event &event)
{
    if (const auto *clicked = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (clicked->button == sf::Mouse::Button::Left)
        {

            for (int i = 0; i < 3; i++)
            {
                for (int j = 0; j < 3; j++)
                {
                    if (m_board[i][j].getGlobalBounds().contains(sf::Vector2f(clicked->position.x, clicked->position.y)))
                    {

                        // Check if the cell is already occupied
                        if (m_boardState[i][j] != GamePiece::PieceType::None)
                        {
                            return;
                        }

                        // CheckWinCondition(m_boardState, m_turnCount);
                        // If the cell is empty, make the move
                        if (m_boardState[i][j] == GamePiece::PieceType::None)
                        {
                            MakeHumanMove(i, j);
                        }
                        
                        return;
                    }
                }
            }
        }
    }
}

void Game::Update()
{
    MakeAIMove();   
}

void Game::Render()
{
    m_window.clear();
    DrawBoard();
    sf::Text title(m_font, "Tic Tac Toe", 30);
    title.setFillColor(sf::Color::Red);
    title.setPosition(sf::Vector2f(m_window.getSize().x / 2.0f - title.getGlobalBounds().size.x / 2.0f, 10.f));

    m_window.draw(title);
    DrawPieces();

    std::string winnerMsg = "";
    if (m_gameMode == GameMode::PlayerVsAI)
    {
        if ((m_gameState == GameState::CircleWin && m_humanPlayer == Player::Circle) ||
            (m_gameState == GameState::CrossWin && m_humanPlayer == Player::Cross))
        {
            winnerMsg = "You won!";
        }
        else if ((m_gameState == GameState::CircleWin && m_humanPlayer != Player::Circle) ||
                 (m_gameState == GameState::CrossWin && m_humanPlayer != Player::Cross))
        {
            winnerMsg = "AI won!";
        }
        else if (m_gameState == GameState::Draw)
        {
            winnerMsg = "It's a Draw!";
        }
    }
    else
    { // PlayerVsPlayer
        if (m_gameState == GameState::CircleWin)
        {
            winnerMsg = "Player 1 won!";
        }
        else if (m_gameState == GameState::CrossWin)
        {
            winnerMsg = "Player 2 won!";
        }
        else if (m_gameState == GameState::Draw)
        {
            winnerMsg = "It's a Draw!";
        }
    }

    sf::Text winnerText(m_font, winnerMsg);
    // Center the text
    sf::FloatRect textBounds = winnerText.getLocalBounds();
    TextAlignCenter(winnerText, m_window);
    TextBackground(sf::Color(0, 0, 255, 150), winnerText, m_window);

    m_window.draw(winnerText);

    m_window.display();
}

void Game::DrawBoard()
{
    // Initialize the board with rectangles
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            m_board[i][j].setSize(sf::Vector2f(80.f, 80.f));
            m_board[i][j].setPosition(sf::Vector2f((m_window.getSize().x / 3.0f) + (100.f * j), (m_window.getSize().y / 3.0f) + (100.f * i)));
            m_board[i][j].setFillColor(sf::Color(0, 255, 0, 225));

            m_window.draw(m_board[i][j]);
        }
    }
}

void Game::DrawPieces()
{
    // Draw all game pieces
    for (const auto &piece : m_pieces)
    {
        piece->Draw(m_window);
    }
}

void Game::MakeHumanMove(int row, int col)
{
    GamePiece::PieceType pieceType;
    if (m_currentPlayer == Player::Circle)
    {
        pieceType = GamePiece::PieceType::Circle;
        m_currentPlayer = Player::Cross;
    }
    else
    {
        pieceType = GamePiece::PieceType::Cross;
        m_currentPlayer = Player::Circle;
    }

    m_boardState[row][col] = pieceType;
    auto piece = std::make_unique<GamePiece>(pieceType, m_board[row][col]);
    m_pieces.push_back(std::move(piece));

    m_turnCount++;
    CheckForGameOver();
}

void Game::MakeAIMove()
{
    // If it's AI mode and it's the AI's turn, make a move
    if (m_gameMode == GameMode::PlayerVsAI && m_currentPlayer != m_humanPlayer)
    {
        Move move = m_aiPlayer->GetBestMove(m_boardState, m_turnCount);

        if (move.row != -1 && move.col != -1)
        {
            m_boardState[move.row][move.col] = m_aiPlayer->GetPlayerSymbol();
            auto piece = std::make_unique<GamePiece>(m_aiPlayer->GetPlayerSymbol(), m_board[move.row][move.col]);
            m_pieces.push_back(std::move(piece));
        }
        m_currentPlayer = m_humanPlayer;
        m_turnCount++;
        CheckForGameOver();
    }
}

void Game::CheckForGameOver()
{
    m_gameState = CheckWinCondition(m_boardState, m_turnCount);
}