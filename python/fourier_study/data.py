import pandas as pd
import yfinance as yf
import numpy as np


def get_stock_data(tickers: list[str], interval: str = '1d', period: str = 'max') -> pd.DataFrame:

    """
    
    Retrives stock data for a universe of tickers for a given
    period and interval. If period and interval not explicitly 
    defined when function is called they will default to interval
     = 1d and period = max
    
    """


    data = yf.download(tickers, interval = interval, period = period)

    return data


def calc_log_prices(data: pd.DataFrame, tickers: list[str]) -> pd.DataFrame:

    """
    
    Takes the dataframe returned from the get_stock_data function
    and calculates the log close prices and concats them into a
    column, called 'Log Close', in a copy of the dataframe
    
    """

    data = data.copy()

    for ticker in tickers:
        data[('Log Close', ticker)] = np.log(data[('Close', ticker)])

    return data
