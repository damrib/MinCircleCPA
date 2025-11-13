#include "gui.h"

void gui::createWindow(
	const char* name,
	const char* appversion,
	const char* appidentifier) noexcept
{
	SDL_SetAppMetadata(name, appversion, appidentifier);

	Uint32 window_flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN;
	window = SDL_CreateWindow(name, width, height, window_flags);

	SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
	SDL_ShowWindow(window);
}


void gui::destroyWindow() noexcept
{
	SDL_DestroyWindow(window);
}

void gui::createRenderer() noexcept
{
	renderer = SDL_CreateRenderer(window, nullptr);
	SDL_SetRenderVSync(renderer, 1);
}

void gui::destroyRenderer() noexcept
{
	SDL_DestroyRenderer(renderer);
}

void generatePoints() {
	
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<> disW(gui::minDrawCoord, gui::width - gui::minDrawCoord);
	std::uniform_real_distribution<> disH(gui::minDrawCoord, gui::height - gui::minDrawCoord);

	gui::points.reserve(gui::nb_points);
	for (int i = 0; i < gui::nb_points; ++i)
	{
		gui::points[i] = geom::Point(disW(gen), disH(gen));
	}

}

void gui::processAppEvent(
	SDL_Event* event) noexcept
{
	if (event->type == SDL_EVENT_QUIT) {
		exit = true;
	}
	else if (event->type == SDL_EVENT_KEY_DOWN) {
		if (event->key.key == SDLK_C)
			generatePoints();
		else if (event->key.key == SDLK_X)
			circle = geom::Ritter(points);
		else if (event->key.key == SDLK_M)
			circle = geom::minidiskI(points);
		else if (event->key.key == SDLK_R)
			circle = geom::minidisk(points);
		else if (event->key.key == SDLK_G)
			circle = geom::minCircle(points);

		std::cout << "res: " << circle.second << std::endl;
	}
}

void gui::PointRender(const geom::Point& point) noexcept {
	SDL_FRect p;
	p.x = point.first;
	p.y = point.second;
	p.w = 5.;
	p.h = 5.;
	SDL_RenderFillRect(renderer, &p);
	SDL_RenderRect(renderer, &p);
}

void gui::drawCircle(
	const geom::Circle& circle, 
	int r, 
	int g, 
	int b, 
	int alpha) noexcept
{

	SDL_SetRenderDrawColor(renderer, r, g, b, alpha);

	for (int i = 0; i < CircleVertex; ++i) {
		double alpha1 = circle.first.first + circle.second * cos(2.0 * i * SDL_PI_D / CircleVertex);
		double beta1 = circle.first.second + circle.second * sin(2.0 * i * SDL_PI_D / CircleVertex);
		double alpha2 = circle.first.first + circle.second * cos(2.0 * (i + 1) * SDL_PI_D / CircleVertex);
		double beta2 = circle.first.second + circle.second * sin(2.0 * (i + 1) * SDL_PI_D / CircleVertex);
		SDL_RenderLine(renderer, alpha1, beta1, alpha2, beta2);
	}
}

void gui::drawLegend(
	float x,
	float y,
	const char* text,
	int r, 
	int g, 
	int b, 
	int alpha) noexcept 
{
	SDL_SetRenderDrawColor(renderer, r, g, b, alpha);
	SDL_RenderDebugText(renderer, x, y, text);
}

void gui::render() noexcept
{
	SDL_SetRenderDrawColorFloat(renderer, 0.95f, 0.95f, 0.95f, 1.00f);
	SDL_RenderClear(renderer);

	for ( const auto& p : points )
	{
		SDL_SetRenderDrawColorFloat(renderer, 0.f, 0.f, 0.95f, 1.00f);
		gui::PointRender(p);
	}
	gui::drawCircle(circle, 128, 0, 128, SDL_ALPHA_OPAQUE);

	gui::drawLegend(gui::x_legend, gui::interline_legend, gui::pointsLegend, 0, 0, 0, SDL_ALPHA_OPAQUE);
	gui::drawLegend(gui::x_legend, 2. * gui::interline_legend, gui::ritterLegend, 0, 0, 0, SDL_ALPHA_OPAQUE);
	gui::drawLegend(gui::x_legend, 3. * gui::interline_legend, gui::minDiskILegend, 0, 0, 0, SDL_ALPHA_OPAQUE);
	gui::drawLegend(gui::x_legend, 4. * gui::interline_legend, gui::minDiskLegend, 0, 0, 0, SDL_ALPHA_OPAQUE);
	gui::drawLegend(gui::x_legend, 5. * gui::interline_legend, gui::naiveLegend, 0, 0, 0, SDL_ALPHA_OPAQUE);

	SDL_RenderPresent(renderer);
}