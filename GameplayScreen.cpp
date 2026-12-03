#include "GameplayScreen.h"
#include "NumberToString.h"

GameplayScreen::GameplayScreen()
{
	audioManager = NULL;
	lastAudioHoveredChest = -1;
	autoRunning = false;
	assistance = 0;
	runButton.setLabel("Run");
	fontLoaded = font.openFromFile("assets/fonts/corbel.ttf");
	if (!fontLoaded)
	{
		fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");
	}
	backgroundLoaded = background.loadFromFile("assets/images/backgrounds/act1.png");
	backgroundAct = 1;
	missionLoaded = missionTexture.loadFromFile("assets/images/ui/mission_panel.png");
	logLoaded = logTexture.loadFromFile("assets/images/ui/action_log_panel.png");
	alarmLoaded = alarmTexture.loadFromFile("assets/images/ui/alarm_panel.png");
	for (int i = 0; i < 8; i++)
	{
		answers[i].setup(intToString(i), 65 + (i % 4) * 70, 430 + (i / 4) * 55, 58, 42);
	}
	stepButton.setup("Step", 1190, 305, 170, 38);
	runButton.setup("Run", 1375, 305, 165, 38);
	submit.setup("Submit", 85, 548, 240, 48);
	restart.setup("Restart", 1190, 818, 175, 50);
	back.setup("Back", 1390, 818, 175, 50);
	tabs[0].setup("Adjacency list", 1190, 305, 170, 38);
	tabs[1].setup("Matrix", 1375, 305, 165, 38);
	tabs[2].setup("Edge list", 1190, 350, 350, 38);
	popupRetry.setup("Retry", 450, 650, 200, 60);
	popupSelect.setup("Level Select", 690, 650, 220, 60);
	popupNext.setup("Next Level", 950, 650, 200, 60);
	actionButton.setup("Impossible", 85, 548, 240, 48);
	altButton.setup("Submit teams", 85, 490, 240, 48);
	starLoaded = starTexture.loadFromFile("assets/images/level_selection/star.png");
	showResult = false;
	leaving = false;
	nextRequested = false;
	result = -1;
	tab = 0;
	clearSelection();
}
void GameplayScreen::setAudioManager(AudioManager* manager)
{
	audioManager = manager;
}

void GameplayScreen::playSound(int effect)
{
	if (audioManager != NULL)
	{
		audioManager->play(effect);
	}
}

void GameplayScreen::clearSelection()
{
	answer = -1;
	for (int i = 0; i < 50; i++)
	{
		vertices[i] = false;
	}
	for (int i = 0; i < 250; i++)
	{
		edges[i] = false;
	}
}
bool GameplayScreen::open(int act, int level)
{
	if (!manager.loadLevel(act, level))
	{
		return false;
	}
	// Each act has its own background picture; reload it only when the act changes.
	renderer.setCompact(flowing());   // level 5.2 is drawn with smaller chests
	if (manager.getLevel().act != backgroundAct)
	{
		backgroundAct = manager.getLevel().act;
		backgroundLoaded = background.loadFromFile("assets/images/backgrounds/act" + intToString(backgroundAct) + ".png");
	}
	showResult = false;
	autoRunning = false;
	assistance = 0;
	runButton.setLabel("Run");
	lastAudioHoveredChest = -1;
	challenge.reset();
	if (scouting())
	{
		scout.reset(manager.getGraph());
	}
	if (scheduling())
	{
		schedule.reset(manager.getGraph());
		actionButton.setLabel("Impossible");
	}
	if (crewing())
	{
		crew.reset(manager.getGraph());
		altButton.setLabel("Submit teams");
		actionButton.setLabel("Not bipartite");
	}
	if (weakPointing())
	{
		weak.reset(manager.getGraph());
		actionButton.setLabel("Submit");
	}
	if (flowing())
	{
		flow.reset(manager.getGraph(), manager.getLevel().source, manager.getLevel().destination);
		altButton.setLabel("Clear path");
		actionButton.setLabel("No more paths");
	}
	clearSelection();
	result = -1;
	tab = 0;
	leaving = false;
	nextRequested = false;
	feedback = scouting() ? "Start at A. Follow adjacency order when there is a tie." : "Select an answer, then Submit.";
	if (scheduling())
	{
		feedback = "Pick a task whose arrows-in are all done.";
	}
	else if (crewing())
	{
		feedback = "Click chests to assign teams. Linked members must be on different teams.";
	}
	else if (weakPointing())
	{
		feedback = "Click the streets whose removal splits the network, then Submit.";
	}
	else if (flowing())
	{
		feedback = "Click S, then the next chests, to build a shortest augmenting path.";
	}
	return true;
}
void GameplayScreen::handleEvent(const Event& event, RenderWindow& window)
{
	if (const Event::KeyPressed* key = event.getIf<Event::KeyPressed>())
	{
		if (key->code == Keyboard::Key::Escape)
		{
			leaving = true;
		}
	}
	const Event::MouseButtonPressed* click = event.getIf<Event::MouseButtonPressed>();
	if (click == NULL || click->button != Mouse::Button::Left)
	{
		return;
	}
	Vector2f mouse = window.mapPixelToCoords(click->position);
	// Modal result controls use the same bounds as the drawn buttons.
	if (showResult)
	{
		if (popupRetry.contains(mouse))
		{
			playSound(AudioManager::BUTTON_CLICK);
			open(manager.getLevel().act, manager.getLevel().level);
		}
		else if (popupSelect.contains(mouse))
		{
			playSound(AudioManager::BUTTON_CLICK);
			leaving = true;
		}
		else if (result > 0 && popupNext.contains(mouse))
		{
			playSound(AudioManager::BUTTON_CLICK);
			nextRequested = true;
		}
		return;
	}
	if (back.contains(mouse))
	{
		playSound(AudioManager::BUTTON_CLICK);
		leaving = true;
		return;
	}
	if (restart.contains(mouse))
	{
		playSound(AudioManager::BUTTON_CLICK);
		open(manager.getLevel().act, manager.getLevel().level);
		return;
	}
	if (scouting())
	{
		scoutClick(mouse);
		return;
	}
	if (scheduling())
	{
		scheduleClick(mouse);
		return;
	}
	if (crewing())
	{
		crewClick(mouse);
		return;
	}
	if (weakPointing())
	{
		weakClick(mouse);
		return;
	}
	if (flowing())
	{
		flowClick(mouse);
		return;
	}
	for (int i = 0; i < 3; i++)
	{
		if (tabs[i].contains(mouse))
		{
			playSound(AudioManager::BUTTON_CLICK);
			tab = i;
			return;
		}
	}
	if (result != -1)
	{
		return;
	}
	int q = challenge.getQuestion();
	if (submit.contains(mouse))
	{
		playSound(AudioManager::BUTTON_CLICK);
		if ((q < 3 || q == 5) && answer == -1)
		{
			feedback = "Choose a number first.";
			return;
		}
		bool correct = challenge.submit(manager.getGraph(), answer, vertices, edges);
		if (correct)
		{
			feedback = "Correct!";
			clearSelection();
		}
		else
		{
			feedback = "Incorrect. Inspect the graph and retry.";
		}
		if (challenge.getMistakes() * manager.getLevel().mistakePenalty >= manager.getLevel().maxHeat)
		{
			result = 0;
			showResult = true;
			playSound(AudioManager::DEFEAT);
		}
		else if (challenge.finished())
		{
			result = challenge.getMistakes() == 0 ? 3 : (challenge.getMistakes() == 1 ? 2 : 1);
			showResult = true;
			playSound(AudioManager::VICTORY);
		}
		else if (!correct)
		{
			playSound(AudioManager::ALARM);
		}
		return;
	}
	if (q < 3 || q == 5)
	{
		for (int i = 0; i < (q == 5 ? 2 : 8); i++)
		{
			if (answers[i].contains(mouse))
			{
				playSound(AudioManager::BUTTON_CLICK);
				answer = i;
			}
		}
	}
	else if (q == 3 || q == 4)
	{
		int id = renderer.pickVertex(manager.getGraph(), mouse);
		if (id >= 0)
		{
			vertices[id] = !vertices[id];
			int target = q == 3 ? 4 : 2;
			if (vertices[id] && manager.getGraph().hasEdge(target, id))
			{
				playSound(AudioManager::CHEST_OPENING);
			}
			else
			{
				playSound(AudioManager::BUTTON_CLICK);
			}
		}
	}
	else
	{
		int id = renderer.pickEdge(manager.getGraph(), mouse);
		if (id >= 0)
		{
			playSound(AudioManager::BUTTON_CLICK);
			edges[id] = !edges[id];
		}
	}
}
void GameplayScreen::text(RenderWindow& window, const string& value, float x, float y, unsigned int size)
{
	if (!fontLoaded)
	{
		return;
	}
	Text label(font, value, size);
	label.setPosition({x, y});
	label.setFillColor(Color(255, 231, 180));
	window.draw(label);
}
// Reuse the original D1 decorative panel textures and title plaques.
void GameplayScreen::plaque(RenderWindow& window, float x, float y, float w, float h)
{
	RectangleShape box({w, h});
	box.setPosition({x, y});
	box.setFillColor(Color(29, 17, 49, 235));
	box.setOutlineColor(Color(230, 174, 70));
	box.setOutlineThickness(3);
	window.draw(box);
}

void GameplayScreen::panel(RenderWindow& window, const Texture& texture, bool loaded, float x, float y, float w, float h)
{
	if (loaded)
	{
		Sprite sprite(texture);
		sprite.setPosition({x, y});
		sprite.setScale({w / texture.getSize().x, h / texture.getSize().y});
		window.draw(sprite);
	}
	else
	{
		plaque(window, x, y, w, h);
	}
}

void GameplayScreen::centered(RenderWindow& window, const string& value, float x, float y, unsigned int size)
{
	if (!fontLoaded)
	{
		return;
	}
	Text label(font, value, size);
	label.setStyle(Text::Bold);
	label.setFillColor(Color(255, 226, 165));
	FloatRect bounds = label.getLocalBounds();
	label.setOrigin({bounds.position.x + bounds.size.x / 2, bounds.position.y + bounds.size.y / 2});
	label.setPosition({x, y});
	window.draw(label);
}

void GameplayScreen::ink(RenderWindow& window, const string& value, float x, float y, unsigned int size)
{
	if (!fontLoaded)
	{
		return;
	}
	Text label(font, value, size);
	label.setPosition({x, y});
	label.setFillColor(logLoaded ? Color(65, 35, 29) : Color(255, 231, 180));
	window.draw(label);
}

void GameplayScreen::draw(RenderWindow& window)
{
	if (backgroundLoaded)
	{
		Sprite sprite(background);
		sprite.setScale({1600.f / background.getSize().x, 900.f / background.getSize().y});
		window.draw(sprite);
	}
	RectangleShape shade({1600, 900});
	shade.setFillColor(Color(20, 12, 35, 55));
	window.draw(shade);

	const Graph& graph = manager.getGraph();
	Vector2f mouse = window.mapPixelToCoords(Mouse::getPosition(window));
	// Play hover only when entering a different chest, never every frame.
	int hoveredChest = -1;
	if (!showResult && result == -1 && window.hasFocus() && window.getViewport(window.getView()).contains(Mouse::getPosition(window)))
	{
		hoveredChest = renderer.pickVertex(graph, mouse);
	}
	if (hoveredChest != lastAudioHoveredChest)
	{
		if (hoveredChest >= 0)
		{
			playSound(AudioManager::CHEST_HOVER);
		}
		lastAudioHoveredChest = hoveredChest;
	}
	int heat = mistakes() * manager.getLevel().mistakePenalty;
	int limit = manager.getLevel().maxHeat;
	int q = challenge.getQuestion();

	plaque(window, 22, 16, 345, 76);
	centered(window, "VAULT HEIST", 194, 54, 35);
	plaque(window, 1008, 16, 570, 76);
	centered(window, "Level " + manager.getLevel().id + " - " + manager.getLevel().title, 1293, 54, 30);
	panel(window, alarmTexture, alarmLoaded, 505, 92, 590, 120);
	centered(window, "HEAT: " + intToString(heat) + " / " + intToString(limit), 800, 145, 26);
	RectangleShape track({280, 7});
	track.setPosition({660, 163});
	track.setFillColor(Color(18, 10, 30));
	window.draw(track);
	RectangleShape fill({280.f * (heat < limit ? heat : limit) / limit, 7});
	fill.setPosition({660, 163});
	fill.setFillColor(Color(230, 75, 48));
	window.draw(fill);

	if (scouting())
	{
		drawScout(window, mouse);
		return;
	}
	if (scheduling())
	{
		drawSchedule(window, mouse);
		return;
	}
	if (crewing())
	{
		drawCrew(window, mouse);
		return;
	}
	if (weakPointing())
	{
		drawWeak(window, mouse);
		return;
	}
	if (flowing())
	{
		drawFlow(window, mouse);
		return;
	}
	panel(window, missionTexture, missionLoaded, 18, 210, 380, 520);
	centered(window, "MISSION", 208, 345, 27);
	text(window, "Question " + intToString(q < 7 ? q + 1 : 7) + " / 7", 58, 372, 22);
	if (result == -1)
	{
		text(window, challenge.prompt(), 58, 402, 19);
		if (q < 3 || q == 5)
		{
			for (int i = 0; i < (q == 5 ? 2 : 8); i++)
			{
				answers[i].setSelected(answer == i);
				answers[i].updateHover(mouse);
				if (fontLoaded)
				{
					answers[i].draw(window, font);
				}
			}
		}
		else
		{
			text(window, q == 6 ? "Click streets to select." : "Click chests to select.", 58, 465, 20);
			text(window, "Click again to deselect.", 58, 495, 18);
		}
		submit.updateHover(mouse);
		if (fontLoaded)
		{
			submit.draw(window, font);
		}
	}
	else
	{
		centered(window, "Attempt finished", 208, 460, 24);
	}
	text(window, "Mistakes: " + intToString(challenge.getMistakes()), 58, 610, 21);
	text(window, "Progress: " + intToString(q) + " / 7", 58, 637, 21);

	// Central graph, with the same gold street style as D1 tree links.
	centered(window, "CITY NETWORK", 800, 245, 25);
	renderer.draw(window, graph, vertices, edges, mouse, q == 3 ? 4 : (q == 4 ? 2 : -1));
	plaque(window, 510, 686, 580, 62);
	centered(window, "UNDIRECTED GRAPH", 800, 703, 23);
	centered(window, "Districts and streets", 800, 731, 18);

	// Original D1 parchment action log, repurposed for graph representations.
	panel(window, logTexture, logLoaded, 1155, 210, 430, 560);
	centered(window, "CITY RECORDS", 1390, 273, 24);
	for (int i = 0; i < 3; i++)
	{
		tabs[i].setSelected(tab == i);
		tabs[i].updateHover(mouse);
		if (fontLoaded)
		{
			tabs[i].draw(window, font);
		}
	}
	if (tab == 0)
	{
		for (int i = 0; i < graph.getVertexCount(); i++)
		{
			string line = graph.getVertex(i)->label + ":  ";
			const AdjNode* node = graph.getNeighbours(i);
			while (node != NULL)
			{
				line += graph.getVertex(node->vertexId)->label + "  ";
				node = node->next;
			}
			ink(window, line, 1210, 410 + i * 42, 25);
		}
	}
	else if (tab == 1)
	{
		for (int i = 0; i < graph.getVertexCount(); i++)
		{
			ink(window, graph.getVertex(i)->label, 1250 + i * 45, 405, 21);
			ink(window, graph.getVertex(i)->label, 1210, 440 + i * 35, 21);
			for (int j = 0; j < graph.getVertexCount(); j++)
			{
				ink(window, graph.hasEdge(i, j) ? "1" : "0", 1250 + j * 45, 440 + i * 35, 21);
			}
		}
	}
	else
	{
		for (int i = 0; i < graph.getEdgeCount(); i++)
		{
			const Edge* e = graph.getEdge(i);
			ink(window, intToString(i) + ":  " + graph.getVertex(e->from)->label + " - " + graph.getVertex(e->to)->label, 1210, 400 + i * 40, 24);
		}
	}

	// Bottom feedback plaque and existing controls.
	plaque(window, 22, 790, 1135, 78);
	if (result == -1)
	{
		text(window, feedback, 45, 814, 24);
	}
	else
	{
		text(window, "Reference: 6 vertices, 7 edges; degree B = 3; E: C,D,F; C: A,B,E", 45, 800, 21);
		text(window, "Matrix A,D = 0; edges incident to D: B-D and D-E", 45, 831, 21);
	}
	restart.updateHover(mouse);
	back.updateHover(mouse);
	if (fontLoaded)
	{
		restart.draw(window, font);
		back.draw(window, font);
	}
	if (showResult)
	{
		drawResultPopup(window);
	}
}
bool GameplayScreen::takeBack()
{
	bool value = leaving;
	leaving = false;
	return value;
}
bool GameplayScreen::takeNext()
{
	bool value = nextRequested;
	nextRequested = false;
	return value;
}

int GameplayScreen::getStars() const
{
	return result;
}

void GameplayScreen::drawResultPopup(RenderWindow& window)
{
	// Darken the gameplay screen, as in Deliverable 1.
	RectangleShape shade({1600.f, 900.f});
	shade.setFillColor(Color(5, 3, 15, 190));
	window.draw(shade);

	// Draw the popup manually using the original D1 colours and borders.
	RectangleShape shadow({800.f, 560.f});
	shadow.setPosition({404.f, 174.f});
	shadow.setFillColor(Color(0, 0, 0, 170));
	window.draw(shadow);

	RectangleShape popup({800.f, 560.f});
	popup.setPosition({400.f, 170.f});
	popup.setFillColor(Color(34, 23, 54));
	popup.setOutlineThickness(5.f);
	popup.setOutlineColor(Color(245, 191, 85));
	window.draw(popup);

	RectangleShape inner({772.f, 532.f});
	inner.setPosition({414.f, 184.f});
	inner.setFillColor(Color::Transparent);
	inner.setOutlineThickness(2.f);
	inner.setOutlineColor(Color(160, 110, 65));
	window.draw(inner);

	bool won = result > 0;
	if (fontLoaded)
	{
		Text heading(font, won ? "LEVEL COMPLETE!" : "MISSION FAILED!", 43);
		heading.setStyle(Text::Bold);
		heading.setFillColor(won ? Color(255, 219, 110) : Color(255, 110, 100));
		FloatRect bounds = heading.getLocalBounds();
		heading.setOrigin({bounds.position.x + bounds.size.x / 2, bounds.position.y + bounds.size.y / 2});
		heading.setPosition({800.f, 235.f});
		window.draw(heading);
	}
	centered(window, won ? (weakPointing() ? "Weak points found successfully!" : (flowing() ? "Escape capacity maximised!" : (scheduling() ? "Heist scheduled successfully!" : (crewing() ? "Crew assigned successfully!" : (scouting() ? "Districts scouted successfully!" : "City mapped successfully!"))))) : "Heat exhausted. Try again!", 800, 290, 25);

	// Retain the original campaign star sprites.
	if (starLoaded)
	{
		for (int i = 0; i < 3; i++)
		{
			Sprite star(starTexture);
			star.setScale({52.f / starTexture.getSize().x, 52.f / starTexture.getSize().y});
			star.setPosition({710.f + i * 64.f, 320.f});
			if (i >= result)
			{
				star.setColor(Color(95, 85, 85, 200));
			}
			window.draw(star);
		}
	}
	centered(window, "Progress: " + intToString(progress()) + "/" + intToString(total()) + "    Mistakes: " + intToString(mistakes()) + "    Stars: " + intToString(result) + "/3", 800, 410, 23);

	RectangleShape separator({680.f, 2.f});
	separator.setPosition({460.f, 449.f});
	separator.setFillColor(Color(160, 110, 65));
	window.draw(separator);
	centered(window, "REFERENCE ANSWERS", 800, 480, 24);
	if (scouting())
	{
		centered(window, "BFS: " + scout.order(manager.getGraph(), true, false) + "    DFS: " + scout.order(manager.getGraph(), true, true), 800, 525, 23);
		centered(window, "Components: " + intToString(scout.componentCount()) + "    Cycle: " + (scout.hasCycle() ? "Yes" : "No"), 800, 560, 23);
	}
	else if (scheduling())
	{
		// One of the valid orders of the first plan (any order that respects every arrow is correct).
		string order = "Round 1, one valid order: ";
		for (int i = 0; i < schedule.getReferenceCount(); i++)
		{
			order += (i > 0 ? " - " : "") + manager.getGraph().getVertex(schedule.getReferenceVertex(i))->label;
		}
		centered(window, order, 800, 525, 23);
		centered(window, "Round 2: C - D - F - C is a cycle, so no schedule exists", 800, 560, 23);
	}
	else if (crewing())
	{
		string teams[2] = {"Team 1:", "Team 2:"};
		for (int v = 0; v < manager.getGraph().getVertexCount(); v++)
		{
			int t = crew.getReferenceTeam(v);
			if (t == 1 || t == 2)
			{
				teams[t - 1] += " " + manager.getGraph().getVertex(v)->label;
			}
		}
		centered(window, "Round 1:  " + teams[0] + "    " + teams[1], 800, 525, 23);
		centered(window, "Round 2: B - D - E is an odd cycle, so it cannot be split", 800, 560, 23);
	}
	else if (weakPointing())
	{
		// Worked out with the removal check: remove each item and count the pieces again.
		const Graph& g = manager.getGraph();
		string bridges = "Bridges:", cuts = "Cut districts:";
		bool firstBridge = true, firstCut = true;
		for (int i = 0; i < g.getEdgeCount(); i++)
		{
			if (WeakPointChallenge::isBridgeByRemoval(g, i))
			{
				bridges += (firstBridge ? " " : ",  ") + g.getVertex(g.getEdge(i)->from)->label + " - " + g.getVertex(g.getEdge(i)->to)->label;
				firstBridge = false;
			}
		}
		for (int v = 0; v < g.getVertexCount(); v++)
		{
			if (WeakPointChallenge::isArticulationByRemoval(g, v))
			{
				cuts += (firstCut ? " " : ", ") + g.getVertex(v)->label;
				firstCut = false;
			}
		}
		centered(window, bridges, 800, 525, 23);
		centered(window, cuts, 800, 560, 23);
	}
	else if (flowing())
	{
		const Graph& g = manager.getGraph();
		for (int p = 0; p < flow.getHistoryCount() && p < 3; p++)
		{
			string line = "Path " + intToString(p + 1) + ": ";
			for (int i = 0; i < flow.getHistoryLength(p); i++)
			{
				line += (i > 0 ? " - " : "") + g.getVertex(flow.getHistoryVertex(p, i))->label;
			}
			line += "   pushes " + intToString(flow.getHistoryPush(p));
			for (int i = 0; i + 1 < flow.getHistoryLength(p); i++)
			{
				if (flow.isHistoryStepBackward(p, i))
				{
					line += "  (takes back " + g.getVertex(flow.getHistoryVertex(p, i + 1))->label + " > " + g.getVertex(flow.getHistoryVertex(p, i))->label + ")";
				}
			}
			centered(window, line, 800, 515.f + p * 31, 21);
		}
		string cut = "Max flow " + intToString(flow.getMaxFlow()) + " = min cut " + intToString(flow.getMinCut()) + "   Cut:";
		bool firstCut = true;
		for (int i = 0; i < g.getEdgeCount(); i++)
		{
			if (flow.isCutEdge(g, i))
			{
				cut += (firstCut ? " " : ", ") + g.getVertex(g.getEdge(i)->from)->label + " > " + g.getVertex(g.getEdge(i)->to)->label;
				firstCut = false;
			}
		}
		centered(window, cut, 800, 515 + 3 * 31, 21);
	}
	else
	{
		centered(window, "6 vertices, 7 edges | Degree B: 3 | E: C,D,F", 800, 525, 23);
		centered(window, "C: A,B,E | Matrix A,D: 0 | D: B-D, D-E", 800, 560, 23);
	}

	Vector2f mouse = window.mapPixelToCoords(Mouse::getPosition(window));
	popupRetry.updateHover(mouse);
	popupSelect.updateHover(mouse);
	if (won)
	{
		popupNext.updateHover(mouse);
	}
	if (fontLoaded)
	{
		popupRetry.draw(window, font);
		popupSelect.draw(window, font);
		if (won)
		{
			popupNext.draw(window, font);
		}
	}
}

// A level is identified by BOTH its act and its number. (Checking only the
// number would mistake level 2 of every other act for the Act 1 scout level.)
bool GameplayScreen::scouting() const
{
	return manager.getLevel().act == 1 && manager.getLevel().level == 2;
}
int GameplayScreen::getAct() const
{
	return manager.getLevel().act;
}
const string& GameplayScreen::getTitle() const
{
	return manager.getLevel().title;
}
bool GameplayScreen::scheduling() const
{
	return manager.getLevel().act == 4 && manager.getLevel().level == 1;
}
bool GameplayScreen::crewing() const
{
	return manager.getLevel().act == 4 && manager.getLevel().level == 2;
}
bool GameplayScreen::weakPointing() const
{
	return manager.getLevel().act == 5 && manager.getLevel().level == 1;
}
bool GameplayScreen::flowing() const
{
	return manager.getLevel().act == 5 && manager.getLevel().level == 2;
}
int GameplayScreen::mistakes() const
{
	if (weakPointing())
	{
		return weak.getMistakes();
	}
	if (flowing())
	{
		return flow.getMistakes();
	}
	if (scheduling())
	{
		return schedule.getMistakes();
	}
	if (crewing())
	{
		return crew.getMistakes();
	}
	return scouting() ? scout.getMistakes() : challenge.getMistakes();
}
int GameplayScreen::progress() const
{
	if (weakPointing())
	{
		return weak.getProgress();
	}
	if (flowing())
	{
		return flow.getProgress();
	}
	if (scheduling())
	{
		return schedule.getProgress();
	}
	if (crewing())
	{
		return crew.getProgress();
	}
	return scouting() ? scout.getStage() : challenge.getQuestion();
}
int GameplayScreen::total() const
{
	return (scheduling() || crewing() || weakPointing() || flowing()) ? 2 : (scouting() ? 4 : 7);
}
void GameplayScreen::scoutAdvance()
{
	if (mistakes() >= manager.getLevel().maxHeat)
	{
		result = 0;
		showResult = true;
		playSound(AudioManager::DEFEAT);
	}
	else if (scout.getStage() == 4)
	{
		result = mistakes() == 0 ? 3 : (mistakes() == 1 ? 2 : 1);
		if (result > 3 - assistance)
		{
			result = 3 - assistance;
		}
		showResult = true;
		playSound(AudioManager::VICTORY);
	}
}
void GameplayScreen::scoutClick(Vector2f mouse)
{
	if (result != -1)
	{
		return;
	}
	int stage = scout.getStage();
	if (submit.contains(mouse))
	{
		if (autoRunning)
		{
			return;
		}
		playSound(AudioManager::BUTTON_CLICK);
		if ((stage < 2 && scout.getPosition() < scout.getCount()) || (stage >= 2 && answer < 0))
		{
			feedback = "Complete the traversal or select an answer first.";
			return;
		}
		if (scout.submit(answer))
		{
			clearSelection();
			feedback = "Correct! Continue to the next stage.";
		}
		else
		{
			feedback = "Incorrect. Inspect the network and try again.";
			if (mistakes() < manager.getLevel().maxHeat)
			{
				playSound(AudioManager::ALARM);
			}
		}
		scoutAdvance();
		return;
	}
	if (stage < 2)
	{
		if (scout.getPosition() == scout.getCount())
		{
			return;
		}
		if (runButton.contains(mouse))
		{
			playSound(AudioManager::BUTTON_CLICK);
			autoRunning = !autoRunning;
			runButton.setLabel(autoRunning ? "Pause" : "Run");
			if (autoRunning)
			{
				assistance = 2;
				traversalClock.restart();
				feedback = "Guided traversal running. Pause to inspect the state.";
			}
			else
			{
				feedback = "Paused. Select a chest, Step, or Run to continue.";
			}
			return;
		}
		if (autoRunning)
		{
			return;
		}
		if (stepButton.contains(mouse))
		{
			if (assistance == 0)
			{
				assistance = 1;
			}
			scoutVisit(scout.expected());
		}
		else
		{
			scoutVisit(renderer.pickVertex(manager.getGraph(), mouse));
		}
	}
	else
	{
		for (int i = 0; i < (stage == 2 ? 7 : 2); i++)
		{
			if (answers[i].contains(mouse))
			{
				answer = i;
				playSound(AudioManager::BUTTON_CLICK);
			}
		}
	}
}
// One visit is shared by manual selection, Step and timed Run.
void GameplayScreen::scoutVisit(int vertex)
{
	if (!manager.getGraph().isValidVertex(vertex) || vertices[vertex])
	{
		return;
	}
	if (scout.choose(vertex))
	{
		vertices[vertex] = true;
		int edge = scout.parentEdge(vertex);
		if (edge >= 0)
		{
			edges[edge] = true;
		}
		playSound(AudioManager::CHEST_OPENING);
		feedback = "Visited " + manager.getGraph().getVertex(vertex)->label + ". Select the next chest.";
		if (scout.getPosition() == scout.getCount())
		{
			autoRunning = false;
			runButton.setLabel("Run");
			feedback = "Traversal complete. Submit to continue.";
		}
	}
	else
	{
		feedback = "Wrong traversal step. Check the queue or stack and adjacency order.";
		if (mistakes() < manager.getLevel().maxHeat)
		{
			playSound(AudioManager::ALARM);
		}
	}
	scoutAdvance();
}

// Called every frame, even when there are no input events.
void GameplayScreen::update(bool focused)
{
	if (!autoRunning || !scouting() || result != -1 || leaving)
	{
		return;
	}
	if (!focused)
	{
		autoRunning = false;
		runButton.setLabel("Run");
		feedback = "Guided traversal paused. Press Run to resume.";
		return;
	}
	if (traversalClock.getElapsedTime().asSeconds() >= 0.8f)
	{
		traversalClock.restart();
		scoutVisit(scout.expected());
	}
}

void GameplayScreen::drawScout(RenderWindow& window, Vector2f mouse)
{
	const Graph& graph = manager.getGraph();
	int stage = scout.getStage();
	panel(window, missionTexture, missionLoaded, 18, 210, 380, 520);
	centered(window, "MISSION", 208, 345, 27);
	text(window, "Stage " + intToString(stage < 4 ? stage + 1 : 4) + " / 4", 58, 372, 22);
	if (result == -1)
	{
		if (stage < 2)
		{
			text(window, stage == 0 ? "BFS: explore level by level." : "DFS: explore depth first.", 58, 402, 19);
			text(window, "Select the next chest.", 58, 450, 20);
			text(window, "Visited: " + intToString(scout.getPosition()) + " / " + intToString(scout.getCount()), 58, 485, 20);
		}
		else
		{
			text(window, stage == 2 ? "How many connected groups?" : "Cycle present? 0=No, 1=Yes", 58, 402, 19);
			for (int i = 0; i < (stage == 2 ? 7 : 2); i++)
			{
				answers[i].setSelected(answer == i);
				answers[i].updateHover(mouse);
				if (fontLoaded)
				{
					answers[i].draw(window, font);
				}
			}
		}
		submit.updateHover(mouse);
		if (fontLoaded)
		{
			submit.draw(window, font);
		}
	}
	text(window, "Mistakes: " + intToString(mistakes()), 58, 610, 21);
	text(window, "Progress: " + intToString(stage) + " / 4", 58, 637, 21);
	centered(window, "DISTRICT NETWORK", 800, 245, 25);
	renderer.draw(window, graph, vertices, edges, mouse, -2);
	plaque(window, 510, 686, 580, 62);
	centered(window, "UNDIRECTED GRAPH", 800, 703, 23);
	centered(window, "Start at A | Use adjacency order", 800, 731, 18);
	panel(window, logTexture, logLoaded, 1155, 210, 430, 560);
	centered(window, "SCOUT RECORDS", 1390, 273, 24);
	if (stage < 2)
	{
		stepButton.setVisible(!autoRunning && scout.getPosition() < scout.getCount());
		runButton.setVisible(scout.getPosition() < scout.getCount());
		stepButton.updateHover(mouse);
		runButton.updateHover(mouse);
		if (fontLoaded)
		{
			stepButton.draw(window, font);
			runButton.draw(window, font);
		}
		ink(window, stage == 0 ? "Queue (front to rear)" : "DFS stack (root to top)", 1210, 370, 22);
		ink(window, scout.frontier(graph), 1210, 405, 24);
		ink(window, "Traversal order", 1210, 455, 22);
		ink(window, scout.order(graph, false, stage == 1), 1210, 490, 24);
		ink(window, "Star limit: " + intToString(3 - assistance) + "/3", 1210, 520, 18);
		ink(window, "Adjacency order:", 1210, 545, 20);
		for (int i = 0; i < graph.getVertexCount(); i++)
		{
			string line = graph.getVertex(i)->label + ": ";
			const AdjNode* node = graph.getNeighbours(i);
			while (node != NULL)
			{
				line += graph.getVertex(node->vertexId)->label + " ";
				node = node->next;
			}
			ink(window, line, 1210 + (i / 3) * 165, 570 + (i % 3) * 30, 20);
		}
	}
	else
	{
		ink(window, "BFS: " + scout.order(graph, true, false), 1210, 375, 22);
		ink(window, "DFS: " + scout.order(graph, true, true), 1210, 420, 22);
		ink(window, "Inspect disconnected groups", 1210, 480, 20);
		ink(window, "and closed paths in the graph.", 1210, 510, 20);
	}
	plaque(window, 22, 790, 1135, 78);
	text(window, feedback, 45, 814, 21);
	restart.updateHover(mouse);
	back.updateHover(mouse);
	if (fontLoaded)
	{
		restart.draw(window, font);
		back.draw(window, font);
	}
	if (showResult)
	{
		drawResultPopup(window);
	}
}

// ======================= Act 4 (Student 2) =======================
// Level 4.1 Schedule the Heist (topological sort) and level 4.2 Crew Assignment (bipartite).
// The rules live in ScheduleChallenge and CrewChallenge. This code only turns clicks into
// calls to those classes and draws the result.

// Shared by both Act 4 levels. First the heat check (too many mistakes means defeat),
// then the victory check. Stars depend only on mistakes: 0 -> 3 stars, 1 -> 2 stars, more -> 1 star.
void GameplayScreen::endCheck(bool levelSolved)
{
	if (mistakes() * manager.getLevel().mistakePenalty >= manager.getLevel().maxHeat)
	{
		result = 0;
		showResult = true;
		playSound(AudioManager::DEFEAT);
	}
	else if (levelSolved)
	{
		result = mistakes() == 0 ? 3 : (mistakes() == 1 ? 2 : 1);
		showResult = true;
		playSound(AudioManager::VICTORY);
	}
}

void GameplayScreen::scheduleClick(Vector2f mouse)
{
	if (result != -1)
	{
		return;
	}
	const Graph& graph = manager.getGraph();
	bool alive = mistakes() * manager.getLevel().mistakePenalty < manager.getLevel().maxHeat;
	if (actionButton.contains(mouse))
	{
		playSound(AudioManager::BUTTON_CLICK);
		if (schedule.declareImpossible())
		{
			feedback = "Correct! The plan has a cycle, so no valid schedule exists.";
		}
		else
		{
			feedback = schedule.getReason();
			if (mistakes() * manager.getLevel().mistakePenalty < manager.getLevel().maxHeat)
			{
				playSound(AudioManager::ALARM);
			}
		}
		endCheck(schedule.isFinished());
		return;
	}
	int id = renderer.pickVertex(graph, mouse);
	if (id < 0 || schedule.isScheduled(id))
	{
		return;
	}
	if (schedule.choose(graph, id))
	{
		playSound(AudioManager::CHEST_OPENING);
		feedback = "Scheduled " + graph.getVertex(id)->label + ". Pick the next task.";
		if (schedule.isRoundDone())
		{
			// Round 1 is solved: swap in the second graph (one extra dependency) and restart Kahn's state.
			manager.loadRound(1);
			schedule.startNextRound(manager.getGraph());
			feedback = "Plan complete! A new dependency arrived. Can every task still be scheduled?";
		}
		else if (schedule.getReadyCount(graph) == 0)
		{
			feedback = "The queue is empty but tasks are left. What does that mean?";
		}
	}
	else
	{
		feedback = schedule.getReason();
		if (alive && mistakes() * manager.getLevel().mistakePenalty < manager.getLevel().maxHeat)
		{
			playSound(AudioManager::ALARM);
		}
	}
	endCheck(false);
}

void GameplayScreen::crewClick(Vector2f mouse)
{
	if (result != -1)
	{
		return;
	}
	const Graph& graph = manager.getGraph();
	int before = crew.getMistakes();
	if (altButton.contains(mouse))
	{
		playSound(AudioManager::BUTTON_CLICK);
		if (crew.submitTeams(graph))
		{
			// Round 1 is solved: swap in the second graph (one extra rivalry) and clear the teams.
			manager.loadRound(1);
			crew.startNextRound(manager.getGraph());
			clearSelection();
			feedback = "Teams accepted! A new rivalry appeared. Can the crew still be split?";
		}
		else
		{
			feedback = crew.getReason();
			if (crew.getMistakes() > before && mistakes() * manager.getLevel().mistakePenalty < manager.getLevel().maxHeat)
			{
				playSound(AudioManager::ALARM);
			}
		}
		endCheck(false);
		return;
	}
	if (actionButton.contains(mouse))
	{
		playSound(AudioManager::BUTTON_CLICK);
		if (crew.declareNotBipartite(graph, edges))
		{
			feedback = "Correct! An odd cycle can never be split into two teams.";
		}
		else
		{
			feedback = crew.getReason();
			if (crew.getMistakes() > before && mistakes() * manager.getLevel().mistakePenalty < manager.getLevel().maxHeat)
			{
				playSound(AudioManager::ALARM);
			}
		}
		endCheck(crew.isFinished());
		return;
	}
	int id = renderer.pickVertex(graph, mouse);
	if (id >= 0)
	{
		crew.cycleTeam(id);
		playSound(AudioManager::CHEST_OPENING);
		return;
	}
	id = renderer.pickEdge(graph, mouse);
	if (id >= 0)
	{
		edges[id] = !edges[id];
		playSound(AudioManager::BUTTON_CLICK);
	}
}

void GameplayScreen::drawSchedule(RenderWindow& window, Vector2f mouse)
{
	const Graph& graph = manager.getGraph();
	panel(window, missionTexture, missionLoaded, 18, 210, 380, 520);
	centered(window, "MISSION", 208, 345, 27);
	text(window, "Round " + intToString(schedule.getRound() + 1) + " / 2", 58, 372, 22);
	if (result == -1)
	{
		text(window, "Click tasks in a valid order.", 58, 402, 19);
		text(window, "Arrows-in must be done first.", 58, 430, 19);
		text(window, "If a cycle blocks the plan,", 58, 475, 19);
		text(window, "press Impossible.", 58, 501, 19);
		actionButton.updateHover(mouse);
		if (fontLoaded)
		{
			actionButton.draw(window, font);
		}
	}
	text(window, "Mistakes: " + intToString(schedule.getMistakes()), 58, 610, 21);
	text(window, "Progress: " + intToString(schedule.getProgress()) + " / 2", 58, 637, 21);

	// Every chest shows its Kahn in-degree ("in: n") or, once scheduled, its place in the order ("#k").
	centered(window, "HEIST PLAN", 800, 245, 25);
	int states[50];
	string captions[50];
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		states[v] = 0;
		captions[v] = "in: " + intToString(schedule.getRemainingInDegree(graph, v));
	}
	for (int i = 0; i < schedule.getScheduledCount(); i++)
	{
		int v = schedule.getScheduledVertex(i);
		states[v] = 1;
		captions[v] = "#" + intToString(i + 1);
	}
	renderer.drawStates(window, graph, states, edges, mouse, captions);
	plaque(window, 510, 686, 580, 62);
	centered(window, "DIRECTED GRAPH", 800, 703, 23);
	centered(window, "An arrow means: first task, then second", 800, 731, 18);

	// Side panel: the state of Kahn's algorithm.
	panel(window, logTexture, logLoaded, 1155, 210, 430, 560);
	centered(window, "SCHEDULE RECORDS", 1390, 273, 24);
	ink(window, "In-degree table (Kahn)", 1210, 366, 21);
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		string line = graph.getVertex(v)->label + ":  " + intToString(schedule.getRemainingInDegree(graph, v));
		if (schedule.isScheduled(v))
		{
			line += "   done";
		}
		ink(window, line, 1210, 394.f + v * 25, 20);
	}
	ink(window, "Queue (in-degree 0)", 1210, 552, 21);
	string queue;
	for (int i = 0; i < schedule.getReadyCount(graph); i++)
	{
		queue += graph.getVertex(schedule.getReadyVertex(graph, i))->label + "  ";
	}
	ink(window, queue.empty() ? "Empty" : queue, 1210, 578, 22);
	ink(window, "Schedule so far", 1210, 616, 21);
	string done;
	for (int i = 0; i < schedule.getScheduledCount(); i++)
	{
		done += (i > 0 ? " - " : "") + graph.getVertex(schedule.getScheduledVertex(i))->label;
	}
	ink(window, done.empty() ? "Empty" : done, 1210, 642, 22);

	plaque(window, 22, 790, 1135, 78);
	text(window, feedback, 45, 814, 21);
	restart.updateHover(mouse);
	back.updateHover(mouse);
	if (fontLoaded)
	{
		restart.draw(window, font);
		back.draw(window, font);
	}
	if (showResult)
	{
		drawResultPopup(window);
	}
}

void GameplayScreen::drawCrew(RenderWindow& window, Vector2f mouse)
{
	const Graph& graph = manager.getGraph();
	panel(window, missionTexture, missionLoaded, 18, 210, 380, 520);
	centered(window, "MISSION", 208, 345, 27);
	text(window, "Round " + intToString(crew.getRound() + 1) + " / 2", 58, 372, 22);
	if (result == -1)
	{
		text(window, "Click a chest to set its team.", 58, 402, 19);
		text(window, "Linked members cannot share.", 58, 428, 19);
		text(window, "Click streets to select them.", 58, 454, 19);
		altButton.updateHover(mouse);
		actionButton.updateHover(mouse);
		if (fontLoaded)
		{
			altButton.draw(window, font);
			actionButton.draw(window, font);
		}
	}
	text(window, "Mistakes: " + intToString(crew.getMistakes()), 58, 610, 21);
	text(window, "Progress: " + intToString(crew.getProgress()) + " / 2", 58, 637, 21);

	// The team is shown by the chest picture AND by the "Team 1" / "Team 2" tag, never by colour alone.
	centered(window, "CREW NETWORK", 800, 245, 25);
	int states[50];
	string captions[50];
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		int t = crew.getTeam(v);
		states[v] = t == 1 ? 1 : (t == 2 ? 3 : 0);
		captions[v] = t == 0 ? "no team" : "Team " + intToString(t);
	}
	renderer.drawStates(window, graph, states, edges, mouse, captions);
	plaque(window, 510, 686, 580, 62);
	centered(window, "UNDIRECTED GRAPH", 800, 703, 23);
	centered(window, "A street links members who cannot share a team", 800, 731, 18);

	// Side panel: the two teams and the conflicts of the current assignment.
	panel(window, logTexture, logLoaded, 1155, 210, 430, 560);
	centered(window, "CREW RECORDS", 1390, 273, 24);
	float y = 366;
	for (int t = 1; t <= 2; t++)
	{
		ink(window, "Team " + intToString(t) + "  (" + intToString(crew.getTeamSize(graph, t)) + ")", 1210, y, 21);
		string members;
		for (int i = 0; i < crew.getTeamSize(graph, t); i++)
		{
			members += graph.getVertex(crew.getTeamVertex(graph, t, i))->label + "  ";
		}
		ink(window, members.empty() ? "Empty" : members, 1210, y + 26, 22);
		y += 70;
	}
	ink(window, "No team  (" + intToString(crew.getTeamSize(graph, 0)) + ")", 1210, y, 21);
	string waiting;
	for (int i = 0; i < crew.getTeamSize(graph, 0); i++)
	{
		waiting += graph.getVertex(crew.getTeamVertex(graph, 0, i))->label + "  ";
	}
	ink(window, waiting.empty() ? "Empty" : waiting, 1210, y + 26, 22);
	y += 68;
	ink(window, "Linked pairs on one team: " + intToString(crew.getConflictCount(graph)), 1210, y, 19);
	int shown = 0;
	for (int i = 0; i < graph.getEdgeCount() && shown < 2; i++)
	{
		if (crew.isConflict(graph, i))
		{
			const Edge* e = graph.getEdge(i);
			ink(window, graph.getVertex(e->from)->label + " - " + graph.getVertex(e->to)->label, 1210, y + 26 + shown * 24, 21);
			shown++;
		}
	}
	int selected = 0;
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (edges[i])
		{
			selected++;
		}
	}
	ink(window, "Selected streets: " + intToString(selected), 1210, 658, 19);

	plaque(window, 22, 790, 1135, 78);
	text(window, feedback, 45, 814, 21);
	restart.updateHover(mouse);
	back.updateHover(mouse);
	if (fontLoaded)
	{
		restart.draw(window, font);
		back.draw(window, font);
	}
	if (showResult)
	{
		drawResultPopup(window);
	}
}

// ======================= Act 5 (Student 2) =======================
// Level 5.1 Find the Weak Point (LowLink) and level 5.2 Escape Capacity (Edmonds-Karp).
// The rules live in WeakPointChallenge and FlowChallenge. This code only turns clicks into
// calls to those classes and draws the result.

void GameplayScreen::weakClick(Vector2f mouse)
{
	if (result != -1)
	{
		return;
	}
	const Graph& graph = manager.getGraph();
	if (actionButton.contains(mouse))
	{
		playSound(AudioManager::BUTTON_CLICK);
		int before = weak.getMistakes();
		if (weak.submit(graph, edges, vertices))
		{
			if (weak.isFinished())
			{
				feedback = "Correct! Removing C, D or F splits the network.";
			}
			else
			{
				// Round 1 is solved: same network, new question. Clear the selection.
				manager.loadRound(1);
				weak.startNextRound(manager.getGraph());
				clearSelection();
				feedback = "Bridges found! Now select every district whose removal splits the network.";
			}
		}
		else
		{
			feedback = weak.getReason();
			if (weak.getMistakes() > before && mistakes() * manager.getLevel().mistakePenalty < manager.getLevel().maxHeat)
			{
				playSound(AudioManager::ALARM);
			}
		}
		endCheck(weak.isFinished());
		return;
	}
	if (weak.getRound() == 0)
	{
		// Round 1: the answer is a set of streets.
		if (renderer.pickVertex(graph, mouse) >= 0)
		{
			return;
		}
		int id = renderer.pickEdge(graph, mouse);
		if (id >= 0)
		{
			edges[id] = !edges[id];
			playSound(AudioManager::BUTTON_CLICK);
		}
	}
	else
	{
		// Round 2: the answer is a set of districts (chests).
		int id = renderer.pickVertex(graph, mouse);
		if (id >= 0)
		{
			vertices[id] = !vertices[id];
			playSound(AudioManager::CHEST_OPENING);
		}
	}
}

void GameplayScreen::flowClick(Vector2f mouse)
{
	if (result != -1)
	{
		return;
	}
	const Graph& graph = manager.getGraph();
	bool alive = mistakes() * manager.getLevel().mistakePenalty < manager.getLevel().maxHeat;
	if (actionButton.contains(mouse))
	{
		playSound(AudioManager::BUTTON_CLICK);
		if (flow.isVerified())
		{
			// The cut was shown; "Finish" ends the level.
			flow.finish();
			feedback = "Escape route secured.";
			endCheck(flow.isFinished());
			return;
		}
		if (flow.declareNoMorePaths(graph))
		{
			feedback = "Correct! Max flow " + intToString(flow.getMaxFlow()) + " = min cut " + intToString(flow.getMinCut()) + ". The cut streets are marked. Press Finish.";
			actionButton.setLabel("Finish");
		}
		else
		{
			feedback = flow.getReason();
			if (mistakes() * manager.getLevel().mistakePenalty < manager.getLevel().maxHeat)
			{
				playSound(AudioManager::ALARM);
			}
		}
		endCheck(false);
		return;
	}
	if (flow.isVerified())
	{
		return;
	}
	if (altButton.contains(mouse))
	{
		playSound(AudioManager::BUTTON_CLICK);
		flow.clearPath();
		feedback = "Path cleared. Start again at S.";
		return;
	}
	int id = renderer.pickVertex(graph, mouse);
	if (id < 0)
	{
		return;
	}
	int outcome = flow.choose(graph, id);
	if (outcome == FlowChallenge::STEP)
	{
		playSound(AudioManager::CHEST_OPENING);
		feedback = "Added " + graph.getVertex(id)->label + " to the path. Keep going until T.";
	}
	else if (outcome == FlowChallenge::PUSHED)
	{
		playSound(AudioManager::CHEST_OPENING);
		feedback = "Pushed " + intToString(flow.getLastPush()) + " along the path. Total flow: " + intToString(flow.getTotalFlow()) + ". Build another path, or press No more paths.";
	}
	else if (outcome == FlowChallenge::MISTAKE)
	{
		feedback = flow.getReason();
		if (alive && mistakes() * manager.getLevel().mistakePenalty < manager.getLevel().maxHeat)
		{
			playSound(AudioManager::ALARM);
		}
	}
	else if (!flow.getReason().empty())
	{
		feedback = flow.getReason();
	}
	endCheck(false);
}

void GameplayScreen::drawWeak(RenderWindow& window, Vector2f mouse)
{
	const Graph& graph = manager.getGraph();
	bool streets = weak.getRound() == 0;
	panel(window, missionTexture, missionLoaded, 18, 210, 380, 520);
	centered(window, "MISSION", 208, 345, 27);
	text(window, "Round " + intToString(weak.getRound() + 1) + " / 2", 58, 372, 22);
	if (result == -1)
	{
		text(window, streets ? "Select every bridge street:" : "Select every cut district:", 58, 402, 19);
		text(window, streets ? "cutting it splits the city." : "removing it splits the city.", 58, 430, 19);
		text(window, streets ? "Click streets, then Submit." : "Click chests, then Submit.", 58, 458, 19);
		actionButton.updateHover(mouse);
		if (fontLoaded)
		{
			actionButton.draw(window, font);
		}
	}
	text(window, "Mistakes: " + intToString(weak.getMistakes()), 58, 610, 21);
	text(window, "Progress: " + intToString(weak.getProgress()) + " / 2", 58, 637, 21);

	// Every chest shows LowLink's numbers: d = discovery order, l = low value. A chosen district gets [x].
	centered(window, "CITY NETWORK", 800, 245, 25);
	int states[50];
	string captions[50];
	string edgeLabels[250];
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		states[v] = vertices[v] ? 1 : 0;
		captions[v] = "d" + intToString(weak.getDiscovery(v)) + " l" + intToString(weak.getLow(v)) + (vertices[v] ? " [x]" : "");
	}
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		edgeLabels[i] = edges[i] ? "chosen" : "";
	}
	renderer.drawStates(window, graph, states, edges, mouse, captions, edgeLabels, true);
	plaque(window, 510, 686, 580, 62);
	centered(window, "UNDIRECTED GRAPH", 800, 703, 23);
	centered(window, "d = discovery order, l = lowest d reachable", 800, 731, 18);

	// Side panel: the algorithm's numbers, the current selection, and the rule LowLink uses.
	panel(window, logTexture, logLoaded, 1155, 210, 430, 560);
	centered(window, "LOWLINK RECORDS", 1390, 273, 24);
	ink(window, "DFS numbers", 1210, 366, 21);
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		ink(window, graph.getVertex(v)->label + ":   d " + intToString(weak.getDiscovery(v)) + "    low " + intToString(weak.getLow(v)), 1210, 394.f + v * 25, 20);
	}
	int chosenEdges = 0, chosenVertices = 0;
	string edgeList, vertexList;
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (edges[i])
		{
			chosenEdges++;
			edgeList += (edgeList.empty() ? "" : ", ") + graph.getVertex(graph.getEdge(i)->from)->label + "-" + graph.getVertex(graph.getEdge(i)->to)->label;
		}
	}
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (vertices[v])
		{
			chosenVertices++;
			vertexList += (vertexList.empty() ? "" : ", ") + graph.getVertex(v)->label;
		}
	}
	ink(window, "Streets chosen: " + (chosenEdges == 0 ? string("none") : (chosenEdges <= 3 ? edgeList : intToString(chosenEdges))), 1210, 576, 19);
	ink(window, "Districts chosen: " + (chosenVertices == 0 ? string("none") : (chosenVertices <= 4 ? vertexList : intToString(chosenVertices))), 1210, 600, 19);
	ink(window, "Bridge: low[child] > d[parent]", 1210, 634, 18);
	ink(window, "Cut point: low[child] >= d[parent]", 1210, 658, 18);

	plaque(window, 22, 790, 1135, 78);
	text(window, feedback, 45, 814, 21);
	restart.updateHover(mouse);
	back.updateHover(mouse);
	if (fontLoaded)
	{
		restart.draw(window, font);
		back.draw(window, font);
	}
	if (showResult)
	{
		drawResultPopup(window);
	}
}

void GameplayScreen::drawFlow(RenderWindow& window, Vector2f mouse)
{
	const Graph& graph = manager.getGraph();
	int sourceId = manager.getLevel().source, sinkId = manager.getLevel().destination;
	bool verified = flow.isVerified();
	panel(window, missionTexture, missionLoaded, 18, 210, 380, 520);
	centered(window, "MISSION", 208, 345, 27);
	text(window, verified ? "Max flow = min cut" : "Total flow: " + intToString(flow.getTotalFlow()), 58, 372, 22);
	if (result == -1)
	{
		text(window, verified ? "No augmenting path is left." : "Build an augmenting path:", 58, 402, 19);
		text(window, verified ? "The CUT streets are the" : "click S, then chests to T.", 58, 428, 19);
		text(window, verified ? "minimum cut. Press Finish." : "Take a shortest path only.", 58, 454, 19);
		if (!verified)
		{
			altButton.updateHover(mouse);
		}
		actionButton.updateHover(mouse);
		if (fontLoaded)
		{
			if (!verified)
			{
				altButton.draw(window, font);
			}
			actionButton.draw(window, font);
		}
	}
	text(window, "Mistakes: " + intToString(flow.getMistakes()), 58, 610, 21);
	text(window, "Progress: " + intToString(flow.getProgress()) + " / 2", 58, 637, 21);

	// Streets of the path being built are drawn thick; so are the min-cut streets once it is shown.
	bool thick[250];
	string edgeLabels[250];
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		thick[i] = verified && flow.isCutEdge(graph, i);
		edgeLabels[i] = intToString(flow.getFlow(i)) + "/" + intToString(graph.getEdge(i)->capacity);
	}
	int states[50];
	string captions[50];
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		states[v] = verified ? (flow.isSourceSide(v) ? 1 : 0) : 0;
		captions[v] = verified ? (flow.isSourceSide(v) ? "S side" : "T side") : "";
	}
	for (int i = 0; i < flow.getPathLength(); i++)
	{
		int v = flow.getPathVertex(i);
		states[v] = 1;
		captions[v] = "step " + intToString(i + 1);
		bool backward = false;
		int street = flow.getPathStreet(graph, i, backward);
		if (street >= 0)
		{
			thick[street] = true;
			edgeLabels[street] += backward ? " undo" : " +";
		}
	}
	captions[sourceId] = "source";
	captions[sinkId] = "sink";
	centered(window, "ESCAPE NETWORK", 800, 245, 25);
	renderer.drawStates(window, graph, states, thick, mouse, captions, edgeLabels, true);
	plaque(window, 510, 686, 580, 62);
	centered(window, "DIRECTED GRAPH", 800, 703, 23);
	centered(window, verified ? "Thick streets form the minimum cut" : "Street label: flow / capacity", 800, 731, 18);

	// Side panel: the residual network. fwd = spare capacity, back = flow that can be taken back
	// (the reverse residual edge).
	panel(window, logTexture, logLoaded, 1155, 210, 430, 560);
	centered(window, "FLOW RECORDS", 1390, 273, 24);
	ink(window, "Street   flow/cap   fwd   back", 1232, 376, 18);
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* e = graph.getEdge(i);
		string line = graph.getVertex(e->from)->label + " > " + graph.getVertex(e->to)->label + "     " + intToString(flow.getFlow(i)) + "/" + intToString(e->capacity) + "      " + intToString(flow.getForwardResidual(graph, i)) + "      " + intToString(flow.getBackwardResidual(i));
		if (verified && flow.isCutEdge(graph, i))
		{
			line += "  CUT";
		}
		ink(window, line, 1224, 402.f + i * 20, 18);
	}
	ink(window, "Total flow: " + intToString(flow.getTotalFlow()), 1210, 590, 21);
	string pathText;
	for (int i = 0; i < flow.getPathLength(); i++)
	{
		pathText += (i > 0 ? " - " : "") + graph.getVertex(flow.getPathVertex(i))->label;
	}
	ink(window, "Path: " + (pathText.empty() ? string("none") : pathText), 1210, 616, 19);
	if (verified)
	{
		ink(window, "Max flow " + intToString(flow.getMaxFlow()) + " = min cut " + intToString(flow.getMinCut()), 1210, 641, 19);
		ink(window, "No augmenting path is left.", 1210, 664, 18);
	}
	else
	{
		ink(window, "Paths pushed: " + intToString(flow.getHistoryCount()), 1210, 641, 19);
		ink(window, "A step needs fwd > 0 or back > 0.", 1210, 664, 18);
	}

	plaque(window, 22, 790, 1135, 78);
	text(window, feedback, 45, 814, 21);
	restart.updateHover(mouse);
	back.updateHover(mouse);
	if (fontLoaded)
	{
		restart.draw(window, font);
		back.draw(window, font);
	}
	if (showResult)
	{
		drawResultPopup(window);
	}
}
