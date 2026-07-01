#include "moose_th_introApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "ModulesApp.h"
#include "MooseSyntax.h"

InputParameters
moose_th_introApp::validParams()
{
  InputParameters params = MooseApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

moose_th_introApp::moose_th_introApp(const InputParameters & parameters) : MooseApp(parameters)
{
  moose_th_introApp::registerAll(_factory, _action_factory, _syntax);
}

moose_th_introApp::~moose_th_introApp() {}

void
moose_th_introApp::registerAll(Factory & f, ActionFactory & af, Syntax & syntax)
{
  ModulesApp::registerAllObjects<moose_th_introApp>(f, af, syntax);
  Registry::registerObjectsTo(f, {"moose_th_introApp"});
  Registry::registerActionsTo(af, {"moose_th_introApp"});

  /* register custom execute flags, action syntax, etc. here */
}

void
moose_th_introApp::registerApps()
{
  registerApp(moose_th_introApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
extern "C" void
moose_th_introApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  moose_th_introApp::registerAll(f, af, s);
}
extern "C" void
moose_th_introApp__registerApps()
{
  moose_th_introApp::registerApps();
}
