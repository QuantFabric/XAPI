#pragma once //防止头文件重复包含定义

#include "public.h"
#include "HSDataType.h"
#include "HSStruct.h"
#include "HSExtendStruct.h"

class CMyNanoShowHelpInfo
{
public:
	//打印认证应答信息
	static void ShowRspAuthenticateInfo(const CHSRspAuthenticateField& refRspAuthenticate)
	{
		printf("\t%30s = %35s\r\n","AppID:",refRspAuthenticate.AppID);
        printf("\t%30s = %35s\r\n","AccountID:",refRspAuthenticate.AccountID);
        printf("\t%30s = %35s\r\n","AuthCode:",refRspAuthenticate.AuthCode);
        printf("\t%30s = %35c\r\n","AppIDType:",refRspAuthenticate.AppIDType);

		return;
	}

	//打印登录应答信息
	static void ShowRspUserLogin(const CHSRspUserLoginField& refRspUserLogin)
	{
		printf("\t%30s = %35d\r\n","BranchID:",refRspUserLogin.BranchID);
        printf("\t%30s = %35s\r\n","AccountID:",refRspUserLogin.AccountID);
        printf("\t%30s = %35s\r\n","UserName:", refRspUserLogin.UserName);
        printf("\t%30s = %35d\r\n","TradingDay:",refRspUserLogin.TradingDay);
        printf("\t%30s = %35d\r\n","PreTradingDay:",refRspUserLogin.PreTradingDay);
        printf("\t%30s = %35c\r\n","BillConfirmFlag:",refRspUserLogin.BillConfirmFlag);
        printf("\t%30s = %35d\r\n","SessionID:",refRspUserLogin.SessionID);
        printf("\t%30s = %35c\r\n","UserApplicationType:",refRspUserLogin.UserApplicationType);
        printf("\t%30s = %35s\r\n","UserApplicationInfo:",refRspUserLogin.UserApplicationInfo);
        printf("\t%30s = %35s\r\n","RiskLevel:",refRspUserLogin.RiskLevel);
        printf("\t%30s = %35s\r\n","LastMacAddress:",refRspUserLogin.LastMacAddress);
        printf("\t%30s = %35s\r\n","LastIPAddress:",refRspUserLogin.LastIPAddress);
        printf("\t%30s = %35d\r\n","LastLoginTime:",refRspUserLogin.LastLoginTime);
        printf("\t%30s = %35d\r\n","CZCETime:",refRspUserLogin.CZCETime);
        printf("\t%30s = %35d\r\n","DCETime:",refRspUserLogin.DCETime);
        printf("\t%30s = %35d\r\n","SHFETime:",refRspUserLogin.SHFETime);
        printf("\t%30s = %35d\r\n","CFFEXTime:",refRspUserLogin.CFFEXTime);
        printf("\t%30s = %35d\r\n","INETime:",refRspUserLogin.INETime);
        printf("\t%30s = %35s\r\n","MaxOrderRef:", refRspUserLogin.MaxOrderRef);
        printf("\t%30s = %35s\r\n","UserID:",refRspUserLogin.UserID);

		return;
	}
    //打印柜台报单错误信息
	static void ShowRspErrorOrderInsert(const CHSRspOrderInsertField& refRspOrderInsert)
	{
        cout<<"************************OnRspErrorOrderInsert Enter!*************************"<<endl;
		printf("\t%30s = %35s\r\n","AccountID:",refRspOrderInsert.AccountID);
        printf("\t%30s = %35s\r\n","OrderSysID:",refRspOrderInsert.OrderSysID);
        printf("\t%30s = %35s\r\n","BrokerOrderID:",refRspOrderInsert.BrokerOrderID);
        printf("\t%30s = %35d\r\n","SessionID:",refRspOrderInsert.SessionID);
        printf("\t%30s = %35s\r\n","OrderRef:",refRspOrderInsert.OrderRef);
        printf("\t%30s = %35s\r\n","InstrumentID:",refRspOrderInsert.InstrumentID);
        printf("\t%30s = %35s\r\n","ExchangeID:",refRspOrderInsert.ExchangeID);
        printf("\t%30s = %35c\r\n","Direction:",refRspOrderInsert.Direction);
        printf("\t%30s = %35c\r\n","OffsetFlag:",refRspOrderInsert.OffsetFlag);
        printf("\t%30s = %35c\r\n","HedgeType:",refRspOrderInsert.HedgeType);
        printf("\t%30s = %35f\r\n","OrderPrice:",refRspOrderInsert.OrderPrice);
        printf("\t%30s = %35f\r\n","OrderVolume:",refRspOrderInsert.OrderVolume);
        printf("\t%30s = %35c\r\n","OrderStatus:",refRspOrderInsert.OrderStatus);
        printf("\t%30s = %35d\r\n","OrderCommand:",refRspOrderInsert.OrderCommand);
        printf("\t%30s = %35d\r\n","InsertTime:",refRspOrderInsert.InsertTime);
        printf("\t%30s = %35f\r\n","MinVolume:",refRspOrderInsert.MinVolume);
        printf("\t%30s = %35f\r\n","SpringPrice:",refRspOrderInsert.SpringPrice);
        printf("\t%30s = %35c\r\n","SwapOrderFlag:",refRspOrderInsert.SwapOrderFlag);
        printf("\t%30s = %35s\r\n","CombPositionID:",refRspOrderInsert.CombPositionID);

		return;
	}

	static void ShowRspOrderAction(const CHSRspOrderActionField& refRspOrderAction)
	{
        cout<<"************************OnRspOrderAction Enter!*************************"<<endl;
		printf("\t%30s = %35s\r\n","AccountID:",refRspOrderAction.AccountID);
        printf("\t%30s = %35s\r\n","OrderSysID:",refRspOrderAction.OrderSysID);
        printf("\t%30s = %35s\r\n","ExchangeID:",refRspOrderAction.ExchangeID);
        printf("\t%30s = %35d\r\n","SessionID:",refRspOrderAction.SessionID);
        printf("\t%30s = %35s\r\n","OrderRef:",refRspOrderAction.OrderRef);
        printf("\t%30s = %35c\r\n","OrderStatus:",refRspOrderAction.OrderStatus);
        printf("\t%30s = %35d\r\n","InsertTime:",refRspOrderAction.InsertTime);
        printf("\t%30s = %35s\r\n","OrderActionRef:",refRspOrderAction.OrderActionRef);
		
		return;	
	}


	static void ShowRspQryPosition(const CHSRspQryPositionField& refRspQryPosition)
	{
        cout<<"************************OnRspQryPosition Enter!*************************"<<endl;
		printf("\t%30s = %35s\r\n","AccountID:",refRspQryPosition.AccountID);
        printf("\t%30s = %35s\r\n","ExchangeID:",refRspQryPosition.ExchangeID);
        printf("\t%30s = %35s\r\n","InstrumentID:",refRspQryPosition.InstrumentID);
        printf("\t%30s = %35c\r\n","Direction:",refRspQryPosition.Direction);
        printf("\t%30s = %35c\r\n","HedgeType:",refRspQryPosition.HedgeType);
        printf("\t%30s = %35f\r\n","YdPositionVolume:",refRspQryPosition.YdPositionVolume);
        printf("\t%30s = %35f\r\n","PositionVolume:",refRspQryPosition.PositionVolume);
        printf("\t%30s = %35f\r\n","TodayPositionVolume:",refRspQryPosition.TodayPositionVolume);
        printf("\t%30s = %35f\r\n","AvailablePositionVolume:",refRspQryPosition.AvailablePositionVolume);
        printf("\t%30s = %35f\r\n","TodayAvailablePositionVolume:",refRspQryPosition.TodayAvailablePositionVolume);
        printf("\t%30s = %35f\r\n","PositionMargin:",refRspQryPosition.PositionMargin);
        printf("\t%30s = %35f\r\n","Premium:",refRspQryPosition.Premium);
        printf("\t%30s = %35f\r\n","Commission:",refRspQryPosition.Commission);
        printf("\t%30s = %35f\r\n","OpenFrozenVolume:",refRspQryPosition.OpenFrozenVolume);
        printf("\t%30s = %35f\r\n","CloseFrozenVolume:",refRspQryPosition.CloseFrozenVolume);
        printf("\t%30s = %35f\r\n","CombVolume:",refRspQryPosition.CombVolume);
        printf("\t%30s = %35f\r\n","ExerciseFrozenVolume:",refRspQryPosition.ExerciseFrozenVolume);
        printf("\t%30s = %35f\r\n","FrozenMargin:",refRspQryPosition.FrozenMargin);
        printf("\t%30s = %35f\r\n","ExerciseFrozenMargin:",refRspQryPosition.ExerciseFrozenMargin);
        printf("\t%30s = %35f\r\n","FrozenPremium:",refRspQryPosition.FrozenPremium);
        printf("\t%30s = %35f\r\n","FrozenCommission:",refRspQryPosition.FrozenCommission);
        printf("\t%30s = %35f\r\n","OpenVolume:",refRspQryPosition.OpenVolume);
        printf("\t%30s = %35f\r\n","CloseVolume:",refRspQryPosition.CloseVolume);
        printf("\t%30s = %35f\r\n","OpenBalance:",refRspQryPosition.OpenBalance);
        printf("\t%30s = %35f\r\n","CloseBalance:",refRspQryPosition.CloseBalance);
        printf("\t%30s = %35f\r\n","OpenCost:",refRspQryPosition.OpenCost);
        printf("\t%30s = %35f\r\n","PositionCost:",refRspQryPosition.PositionCost);
        printf("\t%30s = %35f\r\n","PositionProfit:",refRspQryPosition.PositionProfit);
        printf("\t%30s = %35f\r\n","CloseProfit:",refRspQryPosition.CloseProfit);
        printf("\t%30s = %35f\r\n","OptionsMarketValue:",refRspQryPosition.OptionsMarketValue);
        printf("\t%30s = %35s\r\n","UnderlyingInstrID:",refRspQryPosition.UnderlyingInstrID);
		
		return;	
	}


	static void ShowRspQryTradingAccount(const CHSRspQryTradingAccountField& refRspQryTradingAccount)
	{
        cout<<"************************OnRspQryTradingAccount Enter!*************************"<<endl;
		printf("\t%30s = %35s\r\n","AccountID:",refRspQryTradingAccount.AccountID);
        printf("\t%30s = %35f\r\n","YdBalance:",refRspQryTradingAccount.YdBalance);
        printf("\t%30s = %35f\r\n","YdPositionMargin:",refRspQryTradingAccount.YdPositionMargin);
        printf("\t%30s = %35f\r\n","YdFundEquity:",refRspQryTradingAccount.YdFundEquity);
        printf("\t%30s = %35f\r\n","FundEquity:",refRspQryTradingAccount.FundEquity);
        printf("\t%30s = %35f\r\n","OptionsMarketValue:",refRspQryTradingAccount.OptionsMarketValue);
        printf("\t%30s = %35f\r\n","Equity:",refRspQryTradingAccount.Equity);
        printf("\t%30s = %35f\r\n","AvailableBalance:",refRspQryTradingAccount.AvailableBalance);
        printf("\t%30s = %35f\r\n","WithdrawBalance:",refRspQryTradingAccount.WithdrawBalance);
        printf("\t%30s = %35f\r\n","Margin:",refRspQryTradingAccount.Margin);
        printf("\t%30s = %35f\r\n","FrozenMargin:",refRspQryTradingAccount.FrozenMargin);
        printf("\t%30s = %35f\r\n","ExerciseFrozenMargin:",refRspQryTradingAccount.ExerciseFrozenMargin);
        printf("\t%30s = %35f\r\n","RiskDegree:",refRspQryTradingAccount.RiskDegree);
        printf("\t%30s = %35f\r\n","Premium:",refRspQryTradingAccount.Premium);
        printf("\t%30s = %35f\r\n","FrozenPremium:",refRspQryTradingAccount.FrozenPremium);
        printf("\t%30s = %35f\r\n","Commission:",refRspQryTradingAccount.Commission);
        printf("\t%30s = %35f\r\n","FrozenCommission:",refRspQryTradingAccount.FrozenCommission);
        printf("\t%30s = %35f\r\n","CloseProfit:",refRspQryTradingAccount.CloseProfit);
        printf("\t%30s = %35f\r\n","PositionProfit:",refRspQryTradingAccount.PositionProfit);
        printf("\t%30s = %35f\r\n","CloseProfitByDate:",refRspQryTradingAccount.CloseProfitByDate);
        printf("\t%30s = %35f\r\n","PositionProfitByDate:",refRspQryTradingAccount.PositionProfitByDate);
        printf("\t%30s = %35f\r\n","Deposit:",refRspQryTradingAccount.Deposit);
        printf("\t%30s = %35f\r\n","Withdraw:",refRspQryTradingAccount.Withdraw);
        printf("\t%30s = %35f\r\n","FundMortgage:",refRspQryTradingAccount.FundMortgage);
        printf("\t%30s = %35f\r\n","WarrantMortgage:",refRspQryTradingAccount.WarrantMortgage);
        printf("\t%30s = %35f\r\n","FrozenBalance:",refRspQryTradingAccount.FrozenBalance);
        printf("\t%30s = %35f\r\n","UnFrozenBalance:",refRspQryTradingAccount.UnFrozenBalance);
        printf("\t%30s = %35c\r\n","CurrencyID:",refRspQryTradingAccount.CurrencyID);
        printf("\t%30s = %35f\r\n","HedgeRiskDegree:",refRspQryTradingAccount.HedgeRiskDegree);
        printf("\t%30s = %35f\r\n","ShUsedBuyQuota:",refRspQryTradingAccount.ShUsedBuyQuota);
        printf("\t%30s = %35f\r\n","SzUsedBuyQuota:",refRspQryTradingAccount.SzUsedBuyQuota);
        printf("\t%30s = %35f\r\n","ShAvailableBuyQuota:",refRspQryTradingAccount.ShAvailableBuyQuota);
        printf("\t%30s = %35f\r\n","SzAvailableBuyQuota:",refRspQryTradingAccount.SzAvailableBuyQuota);
        printf("\t%30s = %35f\r\n","YdWarrantMortgage:",refRspQryTradingAccount.YdWarrantMortgage);
		printf("\t%30s = %35f\r\n","RealRiskDegree:",refRspQryTradingAccount.RealRiskDegree);
        printf("\t%30s = %35f\r\n","YdFundMortgage:",refRspQryTradingAccount.YdFundMortgage);
		return;	
	}

	static void ShowRspQryOrder(const CHSOrderField& refRspQryOrder)
	{
        cout<<"************************OnRspQryOrder Enter!*************************"<<endl;
		printf("\t%30s = %35s\r\n","AccountID:",refRspQryOrder.AccountID);
        printf("\t%30s = %35s\r\n","OrderSysID:",refRspQryOrder.OrderSysID);
        printf("\t%30s = %35s\r\n","BrokerOrderID:",refRspQryOrder.BrokerOrderID);
        printf("\t%30s = %35d\r\n","SessionID:",refRspQryOrder.SessionID);
        printf("\t%30s = %35s\r\n","OrderRef:",refRspQryOrder.OrderRef);
        printf("\t%30s = %35s\r\n","ExchangeID:",refRspQryOrder.ExchangeID);
        printf("\t%30s = %35s\r\n","InstrumentID:",refRspQryOrder.InstrumentID);
        printf("\t%30s = %35c\r\n","Direction:",refRspQryOrder.Direction);
        printf("\t%30s = %35c\r\n","OffsetFlag:",refRspQryOrder.OffsetFlag);
        printf("\t%30s = %35c\r\n","HedgeType:",refRspQryOrder.HedgeType);
        printf("\t%30s = %35f\r\n","OrderPrice:",refRspQryOrder.OrderPrice);
        printf("\t%30s = %35f\r\n","OrderVolume:",refRspQryOrder.OrderVolume);
        printf("\t%30s = %35c\r\n","OrderStatus:",refRspQryOrder.OrderStatus);
        printf("\t%30s = %35f\r\n","TradeVolume:",refRspQryOrder.TradeVolume);
        printf("\t%30s = %35f\r\n","CancelVolume:",refRspQryOrder.CancelVolume);
        printf("\t%30s = %35f\r\n","TradePrice:",refRspQryOrder.TradePrice);
        printf("\t%30s = %35d\r\n","TradingDay:",refRspQryOrder.TradingDay);
        printf("\t%30s = %35d\r\n","InsertDate:",refRspQryOrder.InsertDate);
        printf("\t%30s = %35d\r\n","InsertTime:",refRspQryOrder.InsertTime);
        printf("\t%30s = %35d\r\n","ReportTime:",refRspQryOrder.ReportTime);
        printf("\t%30s = %35d\r\n","OrderCommand:",refRspQryOrder.OrderCommand);
        printf("\t%30s = %35f\r\n","MinVolume:",refRspQryOrder.MinVolume);
        printf("\t%30s = %35f\r\n","SpringPrice:",refRspQryOrder.SpringPrice);
        printf("\t%30s = %35c\r\n","SwapOrderFlag:",refRspQryOrder.SwapOrderFlag);
        printf("\t%30s = %35c\r\n","ForceCloseReason:",refRspQryOrder.ForceCloseReason);
        printf("\t%30s = %35s\r\n","ErrorMsg:",refRspQryOrder.ErrorMsg);
        printf("\t%30s = %35s\r\n","UnderlyingInstrID:",refRspQryOrder.UnderlyingInstrID);
        printf("\t%30s = %35c\r\n","OrderSource:",refRspQryOrder.OrderSource);
        printf("\t%30s = %35s\r\n","CombPositionID:",refRspQryOrder.CombPositionID);

		return;	
	}

	static void ShowRspQryTrade(const CHSTradeField& refRspQryTrade)
	{
        cout<<"************************OnRspQryTrade Enter!*************************"<<endl;
		printf("\t%30s = %35s\r\n","AccountID:",refRspQryTrade.AccountID);
        printf("\t%30s = %35s\r\n","TradeID:",refRspQryTrade.TradeID);
        printf("\t%30s = %35s\r\n","OrderSysID:",refRspQryTrade.OrderSysID);
        printf("\t%30s = %35s\r\n","BrokerOrderID:",refRspQryTrade.BrokerOrderID);
        printf("\t%30s = %35d\r\n","SessionID:",refRspQryTrade.SessionID);
        printf("\t%30s = %35s\r\n","OrderRef:",refRspQryTrade.OrderRef);
        printf("\t%30s = %35s\r\n","ExchangeID:",refRspQryTrade.ExchangeID);
        printf("\t%30s = %35s\r\n","InstrumentID:",refRspQryTrade.InstrumentID);
        printf("\t%30s = %35c\r\n","Direction:",refRspQryTrade.Direction);
        printf("\t%30s = %35c\r\n","OffsetFlag:",refRspQryTrade.OffsetFlag);
        printf("\t%30s = %35c\r\n","HedgeType:",refRspQryTrade.HedgeType);
        printf("\t%30s = %35f\r\n","TradeVolume:",refRspQryTrade.TradeVolume);
        printf("\t%30s = %35f\r\n","TradePrice:",refRspQryTrade.TradePrice);
        printf("\t%30s = %35d\r\n","TradingDay:",refRspQryTrade.TradingDay);
        printf("\t%30s = %35d\r\n","TradeTime:",refRspQryTrade.TradeTime);
        printf("\t%30s = %35s\r\n","UnderlyingInstrID:",refRspQryTrade.UnderlyingInstrID);
        printf("\t%30s = %35s\r\n","CombPositionID:",refRspQryTrade.CombPositionID);
        printf("\t%30s = %35f\r\n","CloseProfit:",refRspQryTrade.CloseProfit);
        printf("\t%30s = %35f\r\n","CloseProfitByDate:",refRspQryTrade.CloseProfitByDate);
		return;
	}

	static void ShowRspQryInstrument(const CHSRspQryInstrumentField& refRspQryInstrument)
	{
        cout<<"************************OnRspQryInstrument Enter!*************************"<<endl;
		printf("\t%30s = %35s\r\n","ExchangeID:",refRspQryInstrument.ExchangeID);
        printf("\t%30s = %35s\r\n","InstrumentID:",refRspQryInstrument.InstrumentID);
        printf("\t%30s = %35s\r\n","InstrumentName:",refRspQryInstrument.InstrumentName);
        printf("\t%30s = %35s\r\n","InstrumentEngName:",refRspQryInstrument.InstrumentEngName);
        printf("\t%30s = %35s\r\n","ProductID:",refRspQryInstrument.ProductID);
        printf("\t%30s = %35c\r\n","ProductType:",refRspQryInstrument.ProductType);
        printf("\t%30s = %35f\r\n","MaxMarketOrderVolume:",refRspQryInstrument.MaxMarketOrderVolume);
        printf("\t%30s = %35f\r\n","MinMarketOrderVolume:",refRspQryInstrument.MinMarketOrderVolume);
        printf("\t%30s = %35f\r\n","MaxLimitOrderVolume:",refRspQryInstrument.MaxLimitOrderVolume);
        printf("\t%30s = %35f\r\n","MinLimitOrderVolume:",refRspQryInstrument.MinLimitOrderVolume);
        printf("\t%30s = %35f\r\n","VolumeMultiple:",refRspQryInstrument.VolumeMultiple);
        printf("\t%30s = %35f\r\n","PriceTick:",refRspQryInstrument.PriceTick);
        printf("\t%30s = %35s\r\n","UnderlyingInstrID:",refRspQryInstrument.UnderlyingInstrID);
        printf("\t%30s = %35f\r\n","ExercisePrice:",refRspQryInstrument.ExercisePrice);
        printf("\t%30s = %35c\r\n","OptionsType:",refRspQryInstrument.OptionsType);
        printf("\t%30s = %35c\r\n","TradingFlag:",refRspQryInstrument.TradingFlag);
        printf("\t%30s = %35d\r\n","MarketDate:",refRspQryInstrument.MarketDate);
        printf("\t%30s = %35d\r\n","ExpireDate:",refRspQryInstrument.ExpireDate);
        printf("\t%30s = %35d\r\n","BeginExerciseDate:",refRspQryInstrument.BeginExerciseDate);
        printf("\t%30s = %35d\r\n","EndExerciseDate:",refRspQryInstrument.EndExerciseDate);
        printf("\t%30s = %35d\r\n","BeginDeliveryDate:",refRspQryInstrument.BeginDeliveryDate);
        printf("\t%30s = %35d\r\n","EndDeliveryDate:",refRspQryInstrument.EndDeliveryDate);
        printf("\t%30s = %35c\r\n","CurrencyID:",refRspQryInstrument.CurrencyID);
        printf("\t%30s = %35c\r\n","CombType:",refRspQryInstrument.CombType);
        printf("\t%30s = %35f\r\n","UpperLimitPrice:",refRspQryInstrument.UpperLimitPrice);
        printf("\t%30s = %35f\r\n","LowerLimitPrice:",refRspQryInstrument.LowerLimitPrice);
		return;
	}

	static void ShowRspQryDepthMarketData(const CHSDepthMarketDataField& refRspQryDepthMarketData)
	{
        cout<<"************************OnRspQryDepthMarketData Enter!*************************"<<endl;
		printf("\t%30s = %35d\r\n","TradingDay:",refRspQryDepthMarketData.TradingDay);
        printf("\t%30s = %35s\r\n","InstrumentID:",refRspQryDepthMarketData.InstrumentID);
        printf("\t%30s = %35s\r\n","ExchangeID:",refRspQryDepthMarketData.ExchangeID);
        printf("\t%30s = %35.4f\r\n","LastPrice:",refRspQryDepthMarketData.LastPrice);
        printf("\t%30s = %35.4f\r\n","PreSettlementPrice:",refRspQryDepthMarketData.PreSettlementPrice);
        printf("\t%30s = %35.4f\r\n","PreClosePrice:",refRspQryDepthMarketData.PreClosePrice);
        printf("\t%30s = %35.4f\r\n","OpenPrice:",refRspQryDepthMarketData.OpenPrice);
        printf("\t%30s = %35.4f\r\n","HighestPrice:",refRspQryDepthMarketData.HighestPrice);
        printf("\t%30s = %35.4f\r\n","LowestPrice:",refRspQryDepthMarketData.LowestPrice);
        printf("\t%30s = %35.4f\r\n","TradeVolume:",refRspQryDepthMarketData.TradeVolume);
        printf("\t%30s = %35.4f\r\n","TradeBalance:",refRspQryDepthMarketData.TradeBalance);
        printf("\t%30s = %35.4f\r\n","OpenInterest:",refRspQryDepthMarketData.OpenInterest);
        printf("\t%30s = %35.4f\r\n","ClosePrice:",refRspQryDepthMarketData.ClosePrice);
        printf("\t%30s = %35.4f\r\n","SettlementPrice:",refRspQryDepthMarketData.SettlementPrice);
        printf("\t%30s = %35.4f\r\n","UpperLimitPrice:",refRspQryDepthMarketData.UpperLimitPrice);
        printf("\t%30s = %35.4f\r\n","LowerLimitPrice:",refRspQryDepthMarketData.LowerLimitPrice);
        printf("\t%30s = %35.4f\r\n","PreDelta:",refRspQryDepthMarketData.PreDelta);
        printf("\t%30s = %35.4f\r\n","CurrDelta:",refRspQryDepthMarketData.CurrDelta);
        printf("\t%30s = %35d\r\n","UpdateTime:",refRspQryDepthMarketData.UpdateTime);
        printf("\t%30s = %35.4f\r\n","BidPrice1:",refRspQryDepthMarketData.BidPrice1);
        printf("\t%30s = %35.4f\r\n","BidVolume1:",refRspQryDepthMarketData.BidVolume1);
        printf("\t%30s = %35.4f\r\n","AskPrice1:",refRspQryDepthMarketData.AskPrice1);
        printf("\t%30s = %35.4f\r\n","AskVolume1:",refRspQryDepthMarketData.AskVolume1);
        printf("\t%30s = %35.4f\r\n","BidPrice2:",refRspQryDepthMarketData.BidPrice2);
        printf("\t%30s = %35.4f\r\n","BidVolume2:",refRspQryDepthMarketData.BidVolume2);
        printf("\t%30s = %35.4f\r\n","AskPrice2:",refRspQryDepthMarketData.AskPrice2);
        printf("\t%30s = %35.4f\r\n","AskVolume2:",refRspQryDepthMarketData.AskVolume2);
        printf("\t%30s = %35.4f\r\n","BidPrice3:",refRspQryDepthMarketData.BidPrice3);
        printf("\t%30s = %35.4f\r\n","BidVolume3:",refRspQryDepthMarketData.BidVolume3);
        printf("\t%30s = %35.4f\r\n","AskPrice3:",refRspQryDepthMarketData.AskPrice3);
        printf("\t%30s = %35.4f\r\n","AskVolume3:",refRspQryDepthMarketData.AskVolume3);
        printf("\t%30s = %35.4f\r\n","BidPrice4:",refRspQryDepthMarketData.BidPrice4);
        printf("\t%30s = %35.4f\r\n","BidVolume4:",refRspQryDepthMarketData.BidVolume4);
        printf("\t%30s = %35.4f\r\n","AskPrice4:",refRspQryDepthMarketData.AskPrice4);
        printf("\t%30s = %35.4f\r\n","AskVolume4:",refRspQryDepthMarketData.AskVolume4);
        printf("\t%30s = %35.4f\r\n","BidPrice5:",refRspQryDepthMarketData.BidPrice5);
        printf("\t%30s = %35.4f\r\n","BidVolume5:",refRspQryDepthMarketData.BidVolume5);
        printf("\t%30s = %35.4f\r\n","AskPrice5:",refRspQryDepthMarketData.AskPrice5);
        printf("\t%30s = %35.4f\r\n","AskVolume5:",refRspQryDepthMarketData.AskVolume5);
        printf("\t%30s = %35.4f\r\n","AveragePrice:",refRspQryDepthMarketData.AveragePrice);
        printf("\t%30s = %35.4f\r\n","PreOpenInterest:",refRspQryDepthMarketData.PreOpenInterest);
        printf("\t%30s = %35c\r\n","InstrumentTradeStatus:",refRspQryDepthMarketData.InstrumentTradeStatus);
        printf("\t%30s = %35s\r\n","OpenRestriction:",refRspQryDepthMarketData.OpenRestriction);

		return;
	}

    static void ShowOrderVolume(const CHSRspQryOrderVolumeField& refOrderVolume)
    {
        cout<<"************************CHSRspQryOrderVolume Enter!*************************"<<endl;
        printf("\t%30s = %35s\r\n","AccountID:",refOrderVolume.AccountID);
        printf("\t%30s = %35s\r\n","InstrumentID:",refOrderVolume.InstrumentID);
        printf("\t%30s = %35s\r\n","ExchangeID:",refOrderVolume.ExchangeID);
        printf("\t%30s = %35.4f\r\n","OrderVolume:",refOrderVolume.OrderVolume);
        printf("\t%30s = %35.4f\r\n","LimitedOrderVolume:",refOrderVolume.LimitedOrderVolume);
        printf("\t%30s = %35.4f\r\n","InsertVolume:",refOrderVolume.InsertVolume);
        printf("\t%30s = %35.4f\r\n","GFDCancelVolume:",refOrderVolume.GFDCancelVolume);
        printf("\t%30s = %35.4f\r\n","IOCCancelVolume:",refOrderVolume.IOCCancelVolume);
        printf("\t%30s = %35.4f\r\n","TradeVolume:",refOrderVolume.TradeVolume);
        
    }

	static void ShowRtnOrder(const CHSOrderField& refRtnOrder)
	{
        cout<<"************************OnRtnOrder Enter!************************"<<endl;
		printf("\t%30s = %35s\r\n","AccountID:",refRtnOrder.AccountID);
        printf("\t%30s = %35s\r\n","OrderSysID:",refRtnOrder.OrderSysID);
        printf("\t%30s = %35s\r\n","BrokerOrderID:",refRtnOrder.BrokerOrderID);
        printf("\t%30s = %35d\r\n","SessionID:",refRtnOrder.SessionID);
        printf("\t%30s = %35s\r\n","OrderRef:",refRtnOrder.OrderRef);
        printf("\t%30s = %35s\r\n","ExchangeID:",refRtnOrder.ExchangeID);
        printf("\t%30s = %35s\r\n","InstrumentID:",refRtnOrder.InstrumentID);
        printf("\t%30s = %35c\r\n","Direction:",refRtnOrder.Direction);
        printf("\t%30s = %35c\r\n","OffsetFlag:",refRtnOrder.OffsetFlag);
        printf("\t%30s = %35c\r\n","HedgeType:",refRtnOrder.HedgeType);
        printf("\t%30s = %35f\r\n","OrderPrice:",refRtnOrder.OrderPrice);
        printf("\t%30s = %35f\r\n","OrderVolume:",refRtnOrder.OrderVolume);
        printf("\t%30s = %35c\r\n","OrderStatus:",refRtnOrder.OrderStatus);
        printf("\t%30s = %35f\r\n","TradeVolume:",refRtnOrder.TradeVolume);
        printf("\t%30s = %35f\r\n","CancelVolume:",refRtnOrder.CancelVolume);
        printf("\t%30s = %35f\r\n","TradePrice:",refRtnOrder.TradePrice);
        printf("\t%30s = %35d\r\n","TradingDay:",refRtnOrder.TradingDay);
        printf("\t%30s = %35d\r\n","InsertTime:",refRtnOrder.InsertTime);
        printf("\t%30s = %35d\r\n","ReportTime:",refRtnOrder.ReportTime);
        printf("\t%30s = %35s\r\n","ErrorMsg:",refRtnOrder.ErrorMsg);
        printf("\t%30s = %35d\r\n","SeatIndex:",refRtnOrder.SeatIndex);

		return;
	}

	static void ShowRtnTrade(const CHSTradeField& refRtnTrade)
	{
        cout<<"************************OnRtnTrade Enter!************************"<<endl;
		printf("\t%30s = %35s\r\n","AccountID:",refRtnTrade.AccountID);
        printf("\t%30s = %35s\r\n","TradeID:",refRtnTrade.TradeID);
        printf("\t%30s = %35s\r\n","OrderSysID:",refRtnTrade.OrderSysID);
        printf("\t%30s = %35s\r\n","BrokerOrderID:",refRtnTrade.BrokerOrderID);
        printf("\t%30s = %35d\r\n","SessionID:",refRtnTrade.SessionID);
        printf("\t%30s = %35s\r\n","OrderRef:",refRtnTrade.OrderRef);
        printf("\t%30s = %35s\r\n","ExchangeID:",refRtnTrade.ExchangeID);
        printf("\t%30s = %35s\r\n","InstrumentID:",refRtnTrade.InstrumentID);
        printf("\t%30s = %35c\r\n","Direction:",refRtnTrade.Direction);
        printf("\t%30s = %35c\r\n","OffsetFlag:",refRtnTrade.OffsetFlag);
        printf("\t%30s = %35c\r\n","HedgeType:",refRtnTrade.HedgeType);
        printf("\t%30s = %35f\r\n","TradeVolume:",refRtnTrade.TradeVolume);
        printf("\t%30s = %35f\r\n","TradePrice:",refRtnTrade.TradePrice);
        printf("\t%30s = %35d\r\n","TradingDay:",refRtnTrade.TradingDay);
        printf("\t%30s = %35d\r\n","TradeTime:",refRtnTrade.TradeTime);
        printf("\t%30s = %35s\r\n","UnderlyingInstrID:",refRtnTrade.UnderlyingInstrID);
        printf("\t%30s = %35s\r\n","CombPositionID:",refRtnTrade.CombPositionID);
        printf("\t%30s = %35f\r\n","CloseProfit:",refRtnTrade.CloseProfit);
        printf("\t%30s = %35f\r\n","CloseProfitByDate:",refRtnTrade.CloseProfitByDate);

		return;
	}

    static void ShowRspQrySeatID(const CHSRspQrySeatIDField& refRspQrySeatID)
    {
        cout<<"************************OnRspQrySeatID Enter!*************************"<<endl;
        printf("%30s = %35s\n","ExchangeID:",refRspQrySeatID.ExchangeID);
        printf("%30s = %35d\n","SeatIndex:",refRspQrySeatID.SeatIndex);
        printf("%30s = %35s\n","SeatID:",refRspQrySeatID.SeatID);
        printf("%30s = %35s\n","FrontAddress:",refRspQrySeatID.FrontAddress);

        return;
    }  

    static void ShowRtnExchStatus(const CHSExchangeStatusField* pRtnExchangeStatus)
    {
        printf("************************OnRtnExchStatus! *************************\n");
        printf("%30s = %35s\n","ExchangeID:", pRtnExchangeStatus->ExchangeID);
        printf("%30s = %35c\n","ExchangeStatus:", pRtnExchangeStatus->ExchangeStatus);
        printf("%30s = %35c\n","TradingFlag:", pRtnExchangeStatus->TradingFlag);
    }

    static void ShowRtnQuote(const CHSQuoteField& quote)
    {
        cout << "************************OnRtnQuote!*************************" << endl;
        printf("\t%30s = %35s\r\n", "AccountID:", quote.AccountID);
        printf("\t%30s = %35s\r\n", "InstrumentID:", quote.InstrumentID);
        printf("\t%30s = %35s\r\n", "ExchangeID:", quote.ExchangeID);
        printf("\t%30s = %35s\r\n", "QuoteBrokerID:", quote.QuoteBrokerID);
        printf("\t%30s = %35c\r\n", "OrderStatus:", quote.OrderStatus);

        printf("\t%30s = %35c\r\n", "BidOffsetFlag:", quote.BidOffsetFlag);
        printf("\t%30s = %35c\r\n", "BidHedgeType:", quote.BidHedgeType);
        printf("\t%30s = %35f\r\n", "BidOrderPrice:", quote.BidOrderPrice);
        printf("\t%30s = %35f\r\n", "BidOrderVolume:", quote.BidOrderVolume);

        printf("\t%30s = %35c\r\n", "AskOffsetFlag:", quote.AskOffsetFlag);
        printf("\t%30s = %35c\r\n", "AskHedgeType:", quote.AskHedgeType);
        printf("\t%30s = %35f\r\n", "AskOrderPrice:", quote.AskOrderPrice);
        printf("\t%30s = %35f\r\n", "AskOrderVolume:", quote.AskOrderVolume);	
        
        printf("\t%30s = %35s\r\n", "QuoteRef:", quote.QuoteRef);
        printf("\t%30s = %35s\r\n", "ForQuoteSysID:", quote.ForQuoteSysID);
        printf("\t%30s = %35s\r\n", "ErrorMsg:", quote.ErrorMsg);
        printf("\t%30s = %35s\r\n", "QuoteSysID:", quote.QuoteSysID);
        printf("\t%30s = %35s\r\n", "BidOrderSysID:", quote.BidOrderSysID);
        printf("\t%30s = %35s\r\n", "AskOrderSysID:", quote.AskOrderSysID);
        printf("\t%30s = %35s\r\n", "BidBrokerOrderID:", quote.BidBrokerOrderID);
        printf("\t%30s = %35s\r\n", "AskBrokerOrderID:", quote.AskBrokerOrderID);
        printf("\t%30s = %35s\r\n", "BidOrderRef:", quote.BidOrderRef);
        printf("\t%30s = %35s\r\n", "AskOrderRef:", quote.AskOrderRef);
        
        printf("\t%30s = %35d\r\n", "SessionID:", quote.SessionID);
        printf("\t%30s = %35d\r\n", "TradingDay:", quote.TradingDay);
        printf("\t%30s = %35d\r\n", "InsertDate:", quote.InsertDate);
        printf("\t%30s = %35d\r\n", "InsertTime:", quote.InsertTime);
        printf("\t%30s = %35d\r\n", "ReportTime:", quote.ReportTime);	
        printf("\t%30s = %35c\r\n", "TopOrderType:", quote.TopOrderType);
        
        printf("\t%30s = %35c\r\n", "BidOrderStatus:", quote.BidOrderStatus);
        printf("\t%30s = %35c\r\n", "AskOrderStatus:", quote.AskOrderStatus);
        printf("\t%30s = %35d\r\n", "OrderCommand:", quote.OrderCommand);
        printf("\t%30s = %35d\r\n", "SeatIndex:", quote.SeatIndex);
    }

    static void ShowRspQuote(const CHSRspQuoteInsertField& quote)
    {
        cout << "************************OnRspErrorQuote!*************************" << endl;
        printf("\t%30s = %35s\r\n", "AccountID:", quote.AccountID);
		printf("\t%30s = %35s\r\n", "InstrumentID:", quote.InstrumentID);
		printf("\t%30s = %35s\r\n", "ExchangeID:", quote.ExchangeID);
		printf("\t%30s = %35c\r\n", "AskOffsetFlag:", quote.AskOffsetFlag);
		printf("\t%30s = %35c\r\n", "AskHedgeType:", quote.AskHedgeType);
		printf("\t%30s = %35f\r\n", "AskOrderPrice:", quote.AskOrderPrice);
		printf("\t%30s = %35f\r\n", "AskOrderVolume:", quote.AskOrderVolume);
		printf("\t%30s = %35s\r\n", "AskOrderRef:", quote.AskOrderRef);
		printf("\t%30s = %35c\r\n", "BidOffsetFlag:", quote.BidOffsetFlag);
		printf("\t%30s = %35c\r\n", "BidHedgeType:", quote.BidHedgeType);
		printf("\t%30s = %35f\r\n", "BidOrderPrice:", quote.BidOrderPrice);

		printf("\t%30s = %35f\r\n", "BidOrderVolume:", quote.BidOrderVolume);
		printf("\t%30s = %35s\r\n", "BidOrderRef:", quote.BidOrderRef);
		printf("\t%30s = %35s\r\n", "ForQuoteSysID:", quote.ForQuoteSysID);
		printf("\t%30s = %35s\r\n", "QuoteRef:", quote.QuoteRef);
		printf("\t%30s = %35s\r\n", "QuoteBrokerID:", quote.QuoteBrokerID);
		printf("\t%30s = %35c\r\n", "OrderStatus:", quote.OrderStatus);
		printf("\t%30s = %35s\r\n", "AskOrderSysID:", quote.AskOrderSysID);
		printf("\t%30s = %35d\r\n", "InsertTime:", quote.InsertTime);
		printf("\t%30s = %35s\r\n", "BidOrderSysID:", quote.BidOrderSysID);
		printf("\t%30s = %35d\r\n", "SessionID:", quote.SessionID);
		printf("\t%30s = %35c\r\n", "TopOrderType:", quote.TopOrderType);
		printf("\t%30s = %35s\r\n", "QuoteSysID:", quote.QuoteSysID);
		printf("\t%30s = %35c\r\n", "BidOrderStatus:", quote.BidOrderStatus);
		printf("\t%30s = %35c\r\n", "AskOrderStatus:", quote.AskOrderStatus);
		printf("\t%30s = %35d\r\n", "OrderCommand:", quote.OrderCommand);
        printf("\t%30s = %35d\r\n", "OrderCommand:", quote.OrderCommand);
        printf("\t%30s = %35d\r\n", "SeatIndex:", quote.SeatIndex);
    }

    static void ShowRspQuoteAction(const CHSRspQuoteActionField& quote)
    {
        cout << "************************OnRspQuoteAction!*************************" << endl;
        printf("\t%30s = %35s\r\n", "AccountID:", quote.AccountID);
		printf("\t%30s = %35s\r\n", "QuoteBrokerID:", quote.QuoteSysID);
		printf("\t%30s = %35s\r\n", "ExchangeID:", quote.ExchangeID);
		printf("\t%30s = %35d\r\n", "SessionID:", quote.SessionID);
		printf("\t%30s = %35s\r\n", "QuoteRef:", quote.QuoteRef);
		printf("\t%30s = %35s\r\n", "QuoteActionRef:", quote.QuoteActionRef);
		printf("\t%30s = %35c\r\n", "OrderStatus:", quote.OrderStatus);
		printf("\t%30s = %35d\r\n", "InsertTime:", quote.InsertTime);
		printf("\t%30s = %35s\r\n", "InstrumentID:", quote.InstrumentID);
		printf("\t%30s = %35f\r\n", "BidWithdrawVolume:", quote.BidWithdrawVolume);
		printf("\t%30s = %35f\r\n", "AskWithdrawVolume:", quote.AskWithdrawVolume);
		printf("\t%30s = %35s\r\n", "BidQuoteSysID:", quote.BidQuoteSysID);
		printf("\t%30s = %35s\r\n", "AskQuoteSysID:", quote.AskQuoteSysID);
		printf("\t%30s = %35c\r\n", "BidOrderStatus:", quote.BidOrderStatus);
		printf("\t%30s = %35c\r\n", "AskOrderStatus:", quote.AskOrderStatus);
    }

    static void ShowRtnForQuote(const CHSForQuoteField& refForQuote)
    {
        cout << "************************OnRtnForQuote!*************************" << endl;
        printf("\t%30s = %35s\r\n", "ExchangeID:", refForQuote.ExchangeID);
        printf("\t%30s = %35s\r\n", "InstrumentID:", refForQuote.InstrumentID);
        printf("\t%30s = %35s\r\n", "ForQuoteSysID:", refForQuote.ForQuoteSysID);
        printf("\t%30s = %35d\r\n", "TradingDay:", refForQuote.TradingDay);
        printf("\t%30s = %35d\r\n", "UpdateTime:", refForQuote.UpdateTime);
    }
         
};

#include <string>
#include <fstream>
#include <queue>
#include <mutex>
#include <condition_variable>
class CNanoShowFile
{
private:
    enum class EnumMsgType : uint8_t
    {
        TradeMsgType            = 0x01,             //成交消息
        OrderMsgType            = 0x02,             //委托消息
    };

    static constexpr int32_t MSG_BODY_LEN= 1024;
    struct InnerData
    {
        int64_t         timeStamp;              //时间戳
        char            msgBody[MSG_BODY_LEN];  //消息体
        EnumMsgType     msgType;                //消息类型
    };
public:
     CNanoShowFile(std::string fileName)
        :m_fileName(fileName)
    {
        char timeStampBuf[64] = {};
        int64_t timeStamp = std::chrono::steady_clock::now().time_since_epoch().count();
        snprintf(timeStampBuf, sizeof(timeStampBuf), "%ld", timeStamp);
        m_fileNameOrderRtn.append(timeStampBuf);
        m_fileNameOrderRtn.append("_").append(m_fileName);
        m_fileNameOrderRtn.append("_").append("orderrtn.csv");
        m_fileNameTradeRtn.append(timeStampBuf);
        m_fileNameTradeRtn.append("_").append(m_fileName);
        m_fileNameTradeRtn.append("_").append("tradertn.csv");
    }

    ~CNanoShowFile()
    {
        this->Close();
    }

    void Close()
    {
        m_isRun = false;
        if (m_thread.joinable())
        {
            m_thread.join();
        }

        if (m_fileStreamOrderRtn.is_open())
        {
            m_fileStreamOrderRtn.flush();
            m_fileStreamOrderRtn.close();
        }

        if (m_fileStreamTradeRtn.is_open())
        {
            m_fileStreamTradeRtn.flush();
            m_fileStreamTradeRtn.close();
        }
    }


    template<class T>
    void Write(T& OrderInfo)
    {
        static_assert(sizeof(T) < CNanoShowFile::MSG_BODY_LEN, "WriteEx Msg is too long!!!!!");
        if (false == this->m_bIsInit)
        {
            m_isRun = true;
            m_fileStreamOrderRtn.open(m_fileNameOrderRtn);
            m_fileStreamTradeRtn.open(m_fileNameTradeRtn);
            m_thread = std::thread(&CNanoShowFile::Run, this);
            this->m_bIsInit = true;
        }

        return this->_Write(OrderInfo);
    }

protected:
    void _Write(const CHSTradeField& refTrade)
    {
        InnerData data;
        data.msgType = EnumMsgType::TradeMsgType;
        data.timeStamp = std::chrono::steady_clock::now().time_since_epoch().count();
        memcpy(data.msgBody, &refTrade, (sizeof(CHSTradeField) > sizeof(data.msgBody) ? sizeof(data.msgBody) : sizeof(CHSTradeField)));
      
        std::unique_lock <std::mutex> lck(this->m_msgQueueMutex); // 加锁互斥量
        m_msgQueue.push(data);
        this->m_msgQueueCV.notify_one();
    }

    void _Write(const CHSOrderField& refOrder)
    {

        InnerData data;
        data.msgType = EnumMsgType::OrderMsgType;
        data.timeStamp = std::chrono::steady_clock::now().time_since_epoch().count();
        memcpy(data.msgBody, &refOrder, (sizeof(CHSOrderField) > sizeof(data.msgBody) ? sizeof(data.msgBody) : sizeof(CHSOrderField)));
      
        std::unique_lock <std::mutex> lck(this->m_msgQueueMutex); // 加锁互斥量
        m_msgQueue.push(data);
        this->m_msgQueueCV.notify_one();
    }

    void Run()
    {
        
        //日志线程绑核
        if (-1 != this->m_iCpuId)
        {
            cpu_set_t cpuset;
            CPU_ZERO(&cpuset);
            CPU_SET(this->m_iCpuId, &cpuset);
            pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset);
        }


        if ((false == m_fileStreamOrderRtn.is_open()) ||
            (false == m_fileStreamTradeRtn.is_open()))
        {
            std::cout << "file open Error!!!" << std::endl;
            return;
        }

        while (m_isRun)
        {
            std::unique_lock <std::mutex> lck(this->m_msgQueueMutex);
            std::cv_status cvStatus = this->m_msgQueueCV.wait_for(lck, std::chrono::seconds(10));
            if (std::cv_status::timeout == cvStatus)
            {
                //printf("MsgQueue timeout %d  %d\n", sizeof(CHSTradeField), sizeof(CHSOrderField));
            }

            while (!m_msgQueue.empty())
            {
                InnerData& data = m_msgQueue.front();
                this->_WriteFile(data);
                m_msgQueue.pop();
            }
        }

        m_fileStreamOrderRtn.flush();
        m_fileStreamTradeRtn.flush();
    }

private:
    void _WriteFile(const InnerData& refData)
    {
        switch (refData.msgType)
        {
        case EnumMsgType::TradeMsgType:
            {

               //第一次，先写一下列头
                if (true == this->m_bIsFirstTradeRtn)
                {
                    m_fileStreamTradeRtn << "timeStamp"  ",";
                    m_fileStreamTradeRtn << "AccountID"  ",";
                    m_fileStreamTradeRtn << "TradeID"  ",";
                    m_fileStreamTradeRtn << "OrderSysID"  ",";
                    m_fileStreamTradeRtn << "BrokerOrderID"  << ",";
                    m_fileStreamTradeRtn << "SessionID"  << ",";
                    m_fileStreamTradeRtn << "OrderRef"  << ",";
                    m_fileStreamTradeRtn << "ExchangeID"  << ",";
                    m_fileStreamTradeRtn << "InstrumentID"  << ",";
                    m_fileStreamTradeRtn << "Direction"  << ",";
                    m_fileStreamTradeRtn << "OffsetFlag"  << ",";
                    m_fileStreamTradeRtn << "HedgeType"  << ",";
                    m_fileStreamTradeRtn << "TradeVolume"  << ",";
                    m_fileStreamTradeRtn << "TradePrice"  << ",";
                    m_fileStreamTradeRtn << "TradingDay"  << ",";
                    m_fileStreamTradeRtn << "TradeTime"  << ",";
                    m_fileStreamTradeRtn << "UnderlyingInstrID"  << ",";
                    m_fileStreamTradeRtn << "CombPositionID"  << ",";
                    m_fileStreamTradeRtn << "TradeCommission"  << ",";
                    m_fileStreamTradeRtn << "ExchangeAccountID" << std::endl;
                    this->m_bIsFirstTradeRtn = false;
                }

                CHSTradeField& refTrade = *reinterpret_cast<CHSTradeField*>((void*)(refData.msgBody));
                m_fileStreamTradeRtn << refData.timeStamp<<",";
                m_fileStreamTradeRtn <<  refTrade.AccountID<<",";
                m_fileStreamTradeRtn <<  refTrade.TradeID <<",";
                m_fileStreamTradeRtn  << refTrade.OrderSysID<<",";
                m_fileStreamTradeRtn  << refTrade.BrokerOrderID<<",";
                m_fileStreamTradeRtn  << refTrade.SessionID << ",";
                m_fileStreamTradeRtn  << refTrade.OrderRef << ",";
                m_fileStreamTradeRtn <<  refTrade.ExchangeID << ",";
                m_fileStreamTradeRtn  << refTrade.InstrumentID << ",";
                m_fileStreamTradeRtn  << refTrade.Direction << ",";
                m_fileStreamTradeRtn  << refTrade.OffsetFlag << ",";
                m_fileStreamTradeRtn  << refTrade.HedgeType << ",";
                m_fileStreamTradeRtn  << refTrade.TradeVolume << ",";
                m_fileStreamTradeRtn  << refTrade.TradePrice << ",";
                m_fileStreamTradeRtn  << refTrade.TradingDay << ",";
                m_fileStreamTradeRtn  << refTrade.TradeTime << ",";
                m_fileStreamTradeRtn  << refTrade.UnderlyingInstrID << ",";
                m_fileStreamTradeRtn  << refTrade.CombPositionID << ",";
                m_fileStreamTradeRtn  << refTrade.TradeCommission << ",";
                m_fileStreamTradeRtn  << refTrade.ExchangeAccountID << std::endl;
            }
            break;
        case EnumMsgType::OrderMsgType:
            {
                //第一次，先写一下列头
                if (true == this->m_bIsFirstOrderRtn)
                {
                    m_fileStreamOrderRtn << "timeStamp" <<  ",";
                    m_fileStreamOrderRtn << "AccountID"  << ",";
                    m_fileStreamOrderRtn << "OrderSysID"  << ",";
                    m_fileStreamOrderRtn << "BrokerOrderID" << ",";
                    m_fileStreamOrderRtn << "SessionID"  << ",";
                    m_fileStreamOrderRtn << "OrderRef"  << ",";
                    m_fileStreamOrderRtn << "ExchangeID"  << ",";
                    m_fileStreamOrderRtn << "InstrumentID"  << ",";
                    m_fileStreamOrderRtn << "Direction"  << ",";
                    m_fileStreamOrderRtn << "OffsetFlag" << ",";
                    m_fileStreamOrderRtn << "HedgeType"  << ",";
                    m_fileStreamOrderRtn << "OrderPrice"  << ",";
                    m_fileStreamOrderRtn << "OrderVolume"  << ",";
                    m_fileStreamOrderRtn << "OrderStatus"  << ",";
                    m_fileStreamOrderRtn << "TradeVolume"  << ",";
                    m_fileStreamOrderRtn << "CancelVolume"  << ",";
                    m_fileStreamOrderRtn << "TradePrice"  << ",";
                    m_fileStreamOrderRtn << "TradingDay"  << ",";
                    m_fileStreamOrderRtn << "InsertDate"<< ",";
                    m_fileStreamOrderRtn << "InsertTime"  << ",";
                    m_fileStreamOrderRtn << "ReportTime"  << ",";
                    m_fileStreamOrderRtn << "OrderCommand" << ",";
                    m_fileStreamOrderRtn << "MinVolume"  << ",";
                    m_fileStreamOrderRtn << "SpringPrice"  << ",";
                    m_fileStreamOrderRtn << "SwapOrderFlag"  << ",";
                    m_fileStreamOrderRtn << "ForceCloseReason"  << ",";
                    m_fileStreamOrderRtn << "ErrorMsg"  << ",";
                    m_fileStreamOrderRtn << "UnderlyingInstrID"  << ",";
                    m_fileStreamOrderRtn << "OrderSource"  << ",";
                    m_fileStreamOrderRtn << "CombPositionID"  << ",";
                    m_fileStreamOrderRtn << "ExchangeAccountID"  << ",";
                    m_fileStreamOrderRtn << "SeatIndex" << std::endl;
                    this->m_bIsFirstOrderRtn = false;
                }

                CHSOrderField& refOrder = *reinterpret_cast<CHSOrderField*>((void*)(refData.msgBody));
                m_fileStreamOrderRtn <<  refData.timeStamp << ",";
                m_fileStreamOrderRtn << refOrder.AccountID << ",";
                m_fileStreamOrderRtn << refOrder.OrderSysID << ",";
                m_fileStreamOrderRtn <<  refOrder.BrokerOrderID << ",";
                m_fileStreamOrderRtn << refOrder.SessionID << ",";
                m_fileStreamOrderRtn << refOrder.OrderRef << ",";
                m_fileStreamOrderRtn << refOrder.ExchangeID << ",";
                m_fileStreamOrderRtn << refOrder.InstrumentID << ",";
                m_fileStreamOrderRtn <<  refOrder.Direction << ",";
                m_fileStreamOrderRtn <<  refOrder.OffsetFlag << ",";
                m_fileStreamOrderRtn <<  refOrder.HedgeType << ",";
                m_fileStreamOrderRtn <<   refOrder.OrderPrice << ",";
                m_fileStreamOrderRtn <<  refOrder.OrderVolume << ",";
                m_fileStreamOrderRtn <<  refOrder.OrderStatus << ",";
                m_fileStreamOrderRtn <<  refOrder.TradeVolume << ",";
                m_fileStreamOrderRtn <<  refOrder.CancelVolume << ",";
                m_fileStreamOrderRtn << refOrder.TradePrice << ",";
                m_fileStreamOrderRtn <<  refOrder.TradingDay << ",";
                m_fileStreamOrderRtn <<  refOrder.InsertDate << ",";
                m_fileStreamOrderRtn <<  refOrder.InsertTime << ",";
                m_fileStreamOrderRtn <<  refOrder.ReportTime << ",";
                m_fileStreamOrderRtn <<  refOrder.OrderCommand << ",";
                m_fileStreamOrderRtn <<  refOrder.MinVolume << ",";
                m_fileStreamOrderRtn << refOrder.SpringPrice << ",";
                m_fileStreamOrderRtn <<  refOrder.SwapOrderFlag << ",";
                m_fileStreamOrderRtn <<  refOrder.ForceCloseReason << ",";
                m_fileStreamOrderRtn <<  refOrder.ErrorMsg << ",";
                m_fileStreamOrderRtn <<  refOrder.UnderlyingInstrID << ",";
                m_fileStreamOrderRtn <<  refOrder.OrderSource << ",";
                m_fileStreamOrderRtn <<  refOrder.CombPositionID << ",";
                m_fileStreamOrderRtn <<  refOrder.ExchangeAccountID << ",";
                m_fileStreamOrderRtn << refOrder.SeatIndex << std::endl;
            }
            break;
       
        default:
            break;
        }
    }

private:
    ///转换后的日志记录
    std::string             m_fileNameTradeRtn;      //落地文件名称,委托回报
    std::string             m_fileNameOrderRtn;      //落地文件名称，委托回报
    std::ofstream           m_fileStreamOrderRtn;   //落地文件流对象，成交回报
    std::ofstream           m_fileStreamTradeRtn;   //落地文件流对象，成交回报
    bool  m_bIsFirstOrderRtn = true;
    bool  m_bIsFirstTradeRtn = true;

    std::string m_fileName;

    std::atomic_bool        m_bIsInit;
    std::queue<InnerData>   m_msgQueue;             //消息缓存队列
    std::mutex              m_msgQueueMutex;        //消息缓存队列互斥锁
    std::condition_variable m_msgQueueCV;           //消息缓存队列通知信号量
    std::thread             m_thread;               //文件落地工作线程
    bool                    m_isRun = false;        //运行标识
    int32_t m_iCpuId = -1;
};