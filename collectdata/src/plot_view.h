/*
 * plot_view.h
 *
 * Interactive line chart based on the FOX 2.0 chart classes (FXChart),
 * replaces the gnuplot generated PNG images of the temperature tabs.
 */

#ifndef PLOT_VIEW_H_
#define PLOT_VIEW_H_

#include <fx.h>
#include <FXCharts.h>

#include <ctime>
#include <memory>
#include <string>
#include <vector>

// One line drawn by a PlotView; all series of one plot share the same x samples
struct PlotSeries
{
	std::string         label;
	FXColor             color;
	std::vector<double> y;
};

/**
 * A FX2DPlot that plots time based series.
 *
 * The x values are given in time units ("hours" or "days") relative to
 * a base time, so the axis numbers stay small. The cursor overlay converts
 * them back into a real date and time.
 */
class PlotView : public FX2DPlot
{
	FXDECLARE(PlotView)

protected:
	struct CurveData
	{
		FXCurve *curve;
		std::shared_ptr<FXData> ydata;

		CurveData()
		: curve(nullptr),
		  ydata()
		{}
	};

	std::vector<CurveData> curves;

	// the x samples are the same for every curve, so they are shared
	std::shared_ptr<FXData> xdata;

	time_t   time_base;     // the time at x == 0
	double   seconds_per_x; // seconds in one x unit
	std::string time_unit;  // "hours" or "days"

	bool     cursor_inside;
	FXint    cursor_x;
	FXint    cursor_y;

	void removeCurves();
	void drawLegend( FXDC & dc, const FXRectangle & area ) const;
	void drawCursor( FXDC & dc, const FXRectangle & area ) const;
	std::string timeAt( double x ) const;

	/// FXAxisNumberFormat for the x axes: draw the date/time, not the raw value
	static FXString axisTimeFormat( FXdouble value, FXdouble spacing, void * context );
	FXString axisTimeLabel( FXdouble value, FXdouble spacing ) const;

	PlotView()
	: FX2DPlot(),
	  time_base(0),
	  seconds_per_x(3600.0),
	  time_unit("hours"),
	  cursor_inside(false),
	  cursor_x(0),
	  cursor_y(0)
	{}

public:
	enum {
		ID_LAST = FX2DPlot::ID_LAST
	};

	PlotView( FXComposite *p, FXuint opts = CAPTION_ABOVE|CAPTION_SHOWN );

	virtual void create() override;

	/// The x value 0 is drawn as this time, one x unit is seconds_per_unit seconds
	void setTimeBase( time_t base, double seconds_per_unit, const std::string & unit );

	/// Replace the plotted data; the x samples are shared by all series
	void setSeries( const std::vector<double> & x, const std::vector<PlotSeries> & series );

	long onMotion( FXObject*, FXSelector, void* );
	long onLeave( FXObject*, FXSelector, void* );

	virtual void drawOverlay( FXDC & dc ) const override;

	virtual ~PlotView();
};

#endif /* PLOT_VIEW_H_ */
