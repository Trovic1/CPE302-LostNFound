import type { Metadata } from "next";
import { Inter } from "next/font/google";
import "./globals.css";

const inter = Inter({
  subsets: ["latin"],
  display: "swap",
});

export const metadata: Metadata = {
  title: "Ifiefruity | Fresh fruit catering in Lagos",
  description:
    "Fresh fruit cups, parfaits, platters, and event catering for birthdays, weddings, and corporate moments across Lagos.",
  keywords: [
    "fruit catering Lagos",
    "fruit platters Nigeria",
    "fruit cups Lagos",
    "Ifiefruity",
  ],
};

export default function RootLayout({
  children,
}: Readonly<{
  children: React.ReactNode;
}>) {
  return (
    <html lang="en">
      <body className={inter.className}>{children}</body>
    </html>
  );
}

