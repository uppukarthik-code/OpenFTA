/*
 * stubs.c - no-op implementations of the GUI callback hooks that the
 * OpenFTA engine expects the JNI layer to provide.  In the Swing GUI
 * these drive progress bars, working dialogs and warning pop-ups; a
 * headless run simply ignores them (interrupt checks always say "no").
 */

#include <stdio.h>
#include <string.h>
#include "boolean.h"

/* --- cut set generation hooks (NativeCutSetsDialog) --- */
BOOL GenerateCutSetsCheckForInterrupt(void) { return FALSE; }
void GenerateCutSetsPostScrolledText(const char *title, const char *fileName)
{ (void)title; (void)fileName; }
void GenerateCutSetsCloseWorkingDialog(void) {}
void GenerateCutSetsSetProgressBarMax(int max) { (void)max; }
void GenerateCutSetsProgressBarInc(void) {}

/* --- probability analysis hooks (NativeNumericalProbabilityDialog) --- */
BOOL GenerateNumericalProbabilityCheckForInterrupt(void) { return FALSE; }
void GenerateNumericalProbabilityPostScrolledText(const char *title,
                                                  const char *fileName)
{ (void)title; (void)fileName; }
void GenerateNumericalProbabilityCloseWorkingDialog(void) {}
void GenerateNumericalProbabilityPostWarning(const char *warning,
                                             const char *title)
{ fprintf(stderr, "WARNING: %s (%s)\n", warning, title); }
void GenerateNumericalProbabilitySetProgressBarMax(int max) { (void)max; }
void GenerateNumericalProbabilityProgressBarInc(void) {}

/* --- Monte Carlo hooks (NativeMonteCarloDialog) --- */
BOOL GenerateMonteCarloCheckForInterrupt(void) { return FALSE; }
void GenerateMonteCarloPostScrolledText(const char *title,
                                        const char *fileName)
{ (void)title; (void)fileName; }
void GenerateMonteCarloCloseWorkingDialog(void) {}
void GenerateMonteCarloSetProgressBarMax(int max) { (void)max; }
void GenerateMonteCarloProgressBarInc(void) {}

/* --- PED frame hooks (NativePEDFrame) --- */
void PEDFrameSetWindowTitle(const char *title) { (void)title; }

/* --- FTA frame hooks (NativeFTAFrame) --- */
#include "treeP.h"
#include "tree_pic.h"
#include "primary_events_database.h"
#include "PED_shell.h"

BOOL FTAFrameAskQuestion(const char *question, const char *title)
{ (void)question; (void)title; return TRUE; }
void FTAFramePostWarning(const char *warning, const char *title)
{ fprintf(stderr, "WARNING: %s (%s)\n", warning, title); }
void FTAFramePostError(const char *warning, const char *title)
{ fprintf(stderr, "ERROR: %s (%s)\n", warning, title); }
void FTAFramePostScrolledText(const char *title, const char *fileName)
{ (void)title; (void)fileName; }
void FTAFramePrintTextFile(const char *fileName) { (void)fileName; }
void FTAFrameInvokeCutSetsDialog(void) {}
void FTAFrameInvokeNumericalProbabilityDialog(void) {}
void FTAFrameInvokeMonteCarloDialog(void) {}
void FTAFrameLoadPEDFile(const char *file) { (void)file; }
void FTAFrameNewPEDFile(void) {}
void FTAFrameSetSensitive(int pos, BOOL on) { (void)pos; (void)on; }
void FTAFrameSetWindowTitle(TREE_PIC *tp) { (void)tp; }

/* --- PED frame hooks --- */
BOOL PEDFrameAskQuestion(const char *question, const char *title)
{ (void)question; (void)title; return TRUE; }
void PEDFramePostError(const char *warning, const char *title)
{ fprintf(stderr, "ERROR: %s (%s)\n", warning, title); }
char *PEDFrameGetSelectedId(void) { return NULL; }

PRIMARY_EVENTS_DATABASE *current_database;

/* --- canvas: headless no-op drawing surface --- */
#include "Canvas.h"
#include "JavaCanvas.h"

void CanvasSetLineWidth(Canvas canvas, const unsigned width)
{ (void)canvas; (void)width; }
void CanvasWriteText(Canvas canvas, const char *text, const CanvasCoord start)
{ (void)canvas; (void)text; (void)start; }
void CanvasDrawLine(Canvas canvas, const CanvasCoord start, const CanvasCoord end)
{ (void)canvas; (void)start; (void)end; }
void CanvasFillRectangle(Canvas canvas, const CanvasCoord point,
    const unsigned width, const unsigned height, int symbol_type)
{ (void)canvas; (void)point; (void)width; (void)height; (void)symbol_type; }
void CanvasDrawRectangle(Canvas canvas, const CanvasCoord point,
    const unsigned width, const unsigned height)
{ (void)canvas; (void)point; (void)width; (void)height; }
void CanvasFillPolyline(Canvas canvas, const unsigned num_points,
    const CanvasCoord *points, int symbol_type)
{ (void)canvas; (void)num_points; (void)points; (void)symbol_type; }
void CanvasDrawPolyline(Canvas canvas, const unsigned num_points,
    const CanvasCoord *points)
{ (void)canvas; (void)num_points; (void)points; }
void CanvasClearArc(Canvas canvas, const CanvasCoord point,
    const unsigned width, const unsigned height,
    const int start_angle, const int end_angle)
{ (void)canvas; (void)point; (void)width; (void)height;
  (void)start_angle; (void)end_angle; }
void CanvasFillArc(Canvas canvas, const CanvasCoord point,
    const unsigned width, const unsigned height,
    const int start_angle, const int end_angle, int symbol_type)
{ (void)canvas; (void)point; (void)width; (void)height;
  (void)start_angle; (void)end_angle; (void)symbol_type; }
void CanvasDrawArc(Canvas canvas, const CanvasCoord point,
    const unsigned width, const unsigned height,
    const int start_angle, const int end_angle)
{ (void)canvas; (void)point; (void)width; (void)height;
  (void)start_angle; (void)end_angle; }
unsigned CanvasTextWidth(const Canvas canvas, const char *text)
{ (void)canvas; return text ? 8 * (unsigned)strlen(text) : 0; }
unsigned CanvasFontHeight(const Canvas canvas) { (void)canvas; return 14; }
void JavaCanvasSetPenColour(Canvas canvas, unsigned long colour)
{ (void)canvas; (void)colour; }
