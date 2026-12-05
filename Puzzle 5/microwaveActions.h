#pragma once

#ifndef MICROWAVEACTIONS_H
#define MICROWAVEACTIONS_H

class MicrowaveAction
{
  public:
    virtual ~MicrowaveAction() = default;

    virtual int Apply(int input) const = 0;
};

class ValueAction : public MicrowaveAction
{
  public:
    ValueAction(int v);
    virtual int Apply(int input) const;
  private:
    int value;
};

class MultiplyAction : public MicrowaveAction
{
  public:
    MultiplyAction(int v);
    virtual int Apply(int input) const;
  private:
    int value;
};

class DivideAction : public MicrowaveAction
{
  public:
    DivideAction(int v);
    virtual int Apply(int input) const;
  private:
    int value;
};

class ReplaceAction : public MicrowaveAction
{
  public:
    ReplaceAction(int a, int b);
    virtual int Apply(int input) const;
  private:
    int removedValue;
    int replacementValue;
};

class OctalAction : public MicrowaveAction
{
  public:
    virtual int Apply(int input) const;
};

class BackspaceAction : public MicrowaveAction
{
  public:
    virtual int Apply(int input) const;
};

#endif